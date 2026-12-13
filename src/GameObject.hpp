#pragma once

#include <vector>
#include <string>
#include <format>
#include <stdexcept>

#include <spdlog/spdlog.h>

#include "Types.hpp"
#include "Engine.hpp"


template <ObjectType Type>
	requires RegisteredObjectTypes<Type>
class GameObject
{

using UpdateFunctionPtr = void(*)(GameObject<Type>& self, float delta);
using StaticCollisionFunctionPtr = void(*)(GameObject<Type>& self, GameObject<ObjectType::Static>& Object);
using DynamicCollisionFunctionPtr = void(*)(GameObject<Type>& self, GameObject<ObjectType::Dynamic>& Object);

private:
	// The engine that currently owns all the objects. Set by the engine in its constructor
	inline static Engine* EngineInstance = nullptr; 

	ObjectID ID = 0;
	ObjectID GroupID = 0;

	UpdateFunctionPtr UpdateFunction = nullptr;
	StaticCollisionFunctionPtr StaticCollisionFunction = nullptr;
	DynamicCollisionFunctionPtr DynamicCollisionFunction = nullptr;

	ObjectData<Type>* Data;

public:
	friend class Engine;
	AnyData CustomData = nullptr;

	// Copy Constructor & Copy Assignment
	GameObject(const GameObject<Type>& other) {
		if (EngineInstance == nullptr) {
			throw std::runtime_error("Blokk Error: Engine not created before copying GameObject");
		}

		// Set Data pointer first so GetPosition(), GetVelocity(), and GetFrameNumber() work
		if constexpr (Type == ObjectType::Static) {
			Data = &EngineInstance->m_StaticData;
			ObjectCreationData creationData{
				ObjectType::Static,
				other.GetPosition(),
				other.GetVelocity(),
				other.GetFrameNumber(),
				""
			};
			EngineInstance->AddStaticObject(creationData, this);
			SetAnimation();
		}
		else if constexpr (Type == ObjectType::Dynamic) {
			Data = &EngineInstance->m_DynamicData;
			ObjectCreationData creationData{
				ObjectType::Dynamic,
				other.GetPosition(),
				other.GetVelocity(),
				other.GetFrameNumber(),
				""
			};
			EngineInstance->AddDynamicObject(creationData, this);
			SetAnimation(other.GetAnimationIndex()); // Set animation
		}

		// Copy group and callbacks onto the new object (*this)
		GroupID = other.GroupID;
		UpdateFunction = other.UpdateFunction;
		StaticCollisionFunction = other.StaticCollisionFunction;
		DynamicCollisionFunction = other.DynamicCollisionFunction;
	}
	GameObject& operator=(const GameObject&) = delete;

	// Delete Move Constructor & Move Assignment
	GameObject(GameObject&&) = delete;
	GameObject& operator=(GameObject&&) = delete;


	GameObject(ObjectCreationData& creationData) {
		if (EngineInstance == nullptr) {
			throw std::runtime_error("Blokk Error: Engine not created before creating GameObject");
		}

		if constexpr (Type == ObjectType::Static) {
			EngineInstance->AddStaticObject(creationData, this);
			Data = &EngineInstance->m_StaticData;
		}
		else if constexpr (Type == ObjectType::Dynamic) {
			EngineInstance->AddDynamicObject(creationData, this);
			Data = &EngineInstance->m_DynamicData;
		}
	}


	// Custom data -----------------------------

	template <typename T>
	inline void SetCustomData(const T& _data) {
		CustomData.Set<T>(_data);
	}

	template <typename T>
	[[nodiscard]] inline T* GetCustomData() const {
		return CustomData.Get<T>();
	}

	template <typename T>
	inline void DeleteCustomData() {
		CustomData.Clear();
	}

	// Built-in properties --------------------------------

	[[nodiscard]] inline const std::string& GetGroup() const {
		return *EngineInstance->m_ObjectGroups.at(GroupID);
	}

	void SetGroup(const std::string& group) {
		ObjectID groupId = 0;

		// Group already exists
		if (auto it = EngineInstance->m_GroupLookups.find(group); it != EngineInstance->m_GroupLookups.end()) {
			groupId = it->second;
		}

		// Group needs to be created
		else {
			groupId = EngineInstance->m_GroupCount;
			EngineInstance->m_ObjectGroups.emplace_back(std::make_unique<std::string>(group));
			std::string_view stableKey{ *EngineInstance->m_ObjectGroups.back() };
			EngineInstance->m_GroupLookups.emplace(stableKey, groupId);
			EngineInstance->m_GroupCount++;
		}

		// Store group ID on instance
		GroupID = groupId;
	}
	void SetGroup(const uint32_t groupId) {
		// Store group ID on instance
		GroupID = groupId;
	}


	inline void SetVelocity(const vec2 _vel) {
		uint32_t idx = GetIdx();
		Data->XVelocities[idx] = _vel.x;
		Data->YVelocities[idx] = _vel.y;
	}

	[[nodiscard]] inline vec2 GetVelocity() const {
		uint32_t idx = GetIdx();
		return vec2(Data->XVelocities[idx], Data->YVelocities[idx]);
	}
	[[nodiscard]] inline vector2<float&> GetVelocityRef() {
		uint32_t idx = GetIdx();
		return vector2<float&>(Data->XVelocities[idx], Data->YVelocities[idx]);
	}


	void SetPosition(const vec2 _pos) {
		uint32_t idx = GetIdx();
		Data->XPositions[idx] = _pos.x;
		Data->YPositions[idx] = _pos.y;
	}

	[[nodiscard]] inline vec2 GetPosition() const {
		uint32_t idx = GetIdx();
		return vec2(Data->XPositions[idx], Data->YPositions[idx]);
	}
	[[nodiscard]] inline vector2<float&> GetPositionRef() {
		uint32_t idx = GetIdx();
		return vector2<float&>(Data->XPositions[idx], Data->YPositions[idx]);
	}

	// Collisions -------------------------------------

	void SetCollisionRect(const Rect& rect) {
		if constexpr (Type == ObjectType::Dynamic) {
			EngineInstance->RegisterDynamicCollisionRect(rect, this);
		}
		else if constexpr (Type == ObjectType::Static) {
			EngineInstance->RegisterStaticCollisionRect(rect, this);
		}
	}

	// Animations -------------------------------------------------------------

	// Sets the frame of the current animation. Does nothing if the frame doesn't exist in the current animation
	// (or if the object has no animation yet)
	inline void SetFrameNumber(uint32_t num) {
		Data->FrameNumbers[GetIdx()] = num;
	}
	[[nodiscard]] inline uint32_t GetFrameNumber() const {
		return Data->FrameNumbers[GetIdx()];
	}

	// Sets the animation by the name it was given in the Engine (see Engine::CreateAnimation)
	void SetAnimation(const std::string& name) 
	{
		// Look up the name in the Engine to get the animation's index
		const uint32_t animationIndex = EngineInstance->GetAnimationIndex(name);
		if (animationIndex == UINT32_MAX) {
			auto err_str = std::format("Animation '{}' does not exist in GameObject::SetAnimation()", name);
			throw std::runtime_error(err_str);
		}

		Data->AnimationNumbers[GetIdx()] = animationIndex;
		uint32_t& frameNumber = Data->FrameNumbers[GetIdx()];

		// If the current frame doesn't exist in the new animation, go back to the first one
		if (frameNumber >= EngineInstance->GetAnimationFrameCount(animationIndex))
			frameNumber = 0;
	}
	void SetAnimation(const uint32_t idx) 
	{
		Data->AnimationNumbers[GetIdx()] = idx;
		uint32_t& frameNumber = Data->FrameNumbers[GetIdx()];

		// If the current frame doesn't exist in the new animation, go back to the first one
		if (frameNumber >= EngineInstance->GetAnimationFrameCount(idx))
			frameNumber = 0;
	}
	[[nodiscard]] inline uint32_t GetAnimationIndex() {
		return Data->AnimationNumbers[GetIdx];
	}

	// Custom functions -------------------------------------------

	// Sets the custom update function for this game object
	void SetUpdateFunction(UpdateFunctionPtr func) {
		UpdateFunction = func;
	}

	// Sets the custom collision callback function for this game object
	void SetStaticCollisionFunction(StaticCollisionFunctionPtr func) {
		if constexpr (Type == ObjectType::Static) {
			spdlog::error("Blokk Error: Static objects cannot have a static collision function as static objects can't collide with other static objects");
		}
		StaticCollisionFunction = func;
	}

	void SetDynamicCollisionFunction(DynamicCollisionFunctionPtr func) {
		DynamicCollisionFunction = func;
	}

	void RunStaticCollisionFunction(GameObject<ObjectType::Static>* obj) {
		if (StaticCollisionFunction != nullptr) {
			StaticCollisionFunction(*this, *obj);
		}
	}

	void RunDynamicCollisionFunction(GameObject<ObjectType::Dynamic>* obj) {
		if (DynamicCollisionFunction != nullptr) {
			DynamicCollisionFunction(*this, *obj);
		}
	}

	void RunUpdateFunction(float delta) {
		if (UpdateFunction != nullptr) {
			UpdateFunction(*this, delta);
		}
	}

	// Helpers ---------------------------------------------------

	[[nodiscard]] inline uint32_t GetIdx() const {
		if constexpr (Type == ObjectType::Static)
			return EngineInstance->m_StaticObjectLocations[ID].idx;
		else if constexpr (Type == ObjectType::Dynamic) {
			return EngineInstance->m_DynamicObjectLocations[ID].idx;
		}
	}
	
	[[nodiscard]] inline ObjectType GetType() const {
		return Type;
	}
};
