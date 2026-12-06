#pragma once

#include <vector>
#include <string>
#include <format>
#include <stdexcept>

#include "Types.hpp"
#include "Engine.hpp"

template <ObjectType ObjectType_>
concept RegisteredObjectTypes = ObjectType_ == ObjectType::Static || ObjectType_ == ObjectType::Static;

template <ObjectType ObjectType_>
	requires RegisteredObjectTypes<ObjectType_>
class GameObject
{

using UpdateFunctionPtr = void(GameObject<ObjectType_>::*)(float delta);
using CollisionFunctionPtr = void(GameObject<ObjectType_>::*)(GameObject& Object);
using RectHandle = Handle<std::vector<Rect>>;

private:
	// The engine that currently owns all the objects. Set by the engine in its constructor
	inline static Engine* EngineInstance = nullptr; 

	ObjectID ID;
	RectHandle CollisionRect;
	ObjectType Type = ObjectType_;

	UpdateFunctionPtr UpdateFunction = nullptr;
	CollisionFunctionPtr CollisionFunction = nullptr;

	ObjectData<ObjectType_>* Data;

public:
	friend class Engine;


	// Delete Copy Constructor & Copy Assignment
	GameObject(const GameObject&) = delete;
	GameObject& operator=(const GameObject&) = delete;

	// Delete Move Constructor & Move Assignment
	GameObject(GameObject&&) = delete;
	GameObject& operator=(GameObject&&) = delete;


	GameObject(ObjectCreationData& creationData) {
		if (EngineInstance == nullptr) {
			throw std::runtime_error("Blokk Error: Engine not created before creating GameObject");
		}

		Type = creationData.type;
		EngineInstance->AddObject(creationData, this);


		if constexpr (ObjectType_ == ObjectType::Static) {
			Data = &EngineInstance->m_StaticData;
		}
		else if constexpr (ObjectType_ == ObjectType::Dynamic) {
			Data = &EngineInstance->m_DynamicData;
		}
	}


	inline void SetVelocity(const vec2 _vel) {
		uint32_t idx = GetIdx;
		data.XVelocities[idx] = _vel.x;
		data.YVelocities[idx] = _vel.y;
	}

	[[nodiscard]] inline vec2 GetVelocity() {
		uint32_t idx = GetIdx();
		return vec2(data.XVelocities[idx], data.YVelocities[idx]);
	}
	[[nodiscard]] inline vector2<float&> GetVelocityRef() {
		uint32_t idx = GetIdx();
		return vector2<float&>(data.XVelocities[idx], data.YVelocities[idx]);
	}


	void SetPosition(const vec2 _pos) {
		uint32_t idx = GetIdx();
		data.XPositions[idx] = _pos.x;
		data.YPositions[idx] = _pos.y;
	}

	[[nodiscard]] inline vec2 GetPosition() {
		uint32_t idx = GetIdx();
		return vec2(data.XPositions[idx], data.YPositions[idx]);
	}
	[[nodiscard]] inline vector2<float&> GetPositionRef() {
		uint32_t idx = GetIdx();
		return vector2<float&>(data.XPositions[idx], data.YPositions[idx]);
	}

	// Collisions -------------------------------------

	void SetCollisionRect(const Rect& rect) {
		if (CollisionRect.IsValid()) {
			// Set the var
			CollisionRect.get() = rect;	
		}
		else {
			// Tell engine to register
			EngineInstance->RegisterCollisionRect(rect, this);
		}
	}

	// Animations -------------------------------------------------------------

	// Sets the frame of the current animation. Does nothing if the frame doesn't exist in the current animation
	// (or if the object has no animation yet)
	void SetFrameNumber(uint32_t num) {
		Data.FrameNumbers[GetIdx()] = num;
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

		AnimationNumber.get() = animationIndex;

		// If the current frame doesn't exist in the new animation, go back to the first one
		if (FrameNumber.get() >= EngineInstance->GetAnimationFrameCount(animationIndex))
			FrameNumber.get() = 0;
	}

	// Custom functions -------------------------------------------

	// Sets the custom update function for this game object
	void SetUpdateFunction(UpdateFunctionPtr func) {
		UpdateFunction = func;
	}

	// Sets the custom collision callback function for this game object
	void SetCollisionFunction(CollisionFunctionPtr func) {
		CollisionFunction = func;
	}

	void RunCollisionFunction(GameObject* obj) {
		if (CollisionFunction != nullptr) {
			(this->*CollisionFunction)(*obj);
		}
	}

	void RunUpdateFunction(float delta) {
		if (UpdateFunction != nullptr) {
			(this->*UpdateFunction)(delta);
		}
	}

	// Helpers ---------------------------------------------------

	[[nodiscard]] inline uint32_t GetIdx() {
		return EngineInstance->m_DynamicObjectLocations[ID].idx;
	}
	
	[[nodiscard]] inline ObjectType GetType() {
		return ObjectType_;
	}
};
