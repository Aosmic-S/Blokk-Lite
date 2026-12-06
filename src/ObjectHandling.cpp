#include "Engine.hpp"
#include "GameObject.hpp"

template <ObjectType ObjectType_>
void Engine::AddObjectFn(ObjectCreationData& creationData, GameObject<ObjectType_>* object) 
{
	// Index in data
	uint32_t idx = data.XPositions.size() - 1;
	
	// Set object ID
	if constexpr (ObjectType_ == ObjectType::Dynamic) {
		object->ID = m_DynamicObjectLocations.size();
	}
	else if constexpr (ObjectType_ == ObjectType::Static) {
		object->ID = m_StaticObjectLocations.size();
	}

	ObjectData* data;
	if constexpr (ObjectType_ == ObjectType::Dynamic) {
		data = &m_DynamicData;
		m_DynamicObjectLocations.push_back({ object, idx, creationData.type });

		// Velocity
		auto& vel = creationData.velocity;
		data->XVelocities.push_back(vel.x);
		data->YVelocities.push_back(vel.y);
	}
	else if constexpr (ObjectType_ == ObjectType::Static) {
		data = &m_StaticData;
		m_StaticObjectLocations.push_back({ object, idx, creationData.type });
	}

	// Position
	auto& pos = creationData->position;
	data->XPositions.push_back(pos.x);
	data->YPositions.push_back(pos.y);

	// Animation data
	m_AnimationNumbers.push_back(GetAnimationIndex(creationData.animationName));
	m_FrameNumbers.push_back(creationData.frameNumber);

	// Trackers
	uint32_t idx = m_XPositions.size() - 1;
	m_ObjectLocationData.push_back({object, UINT32_MAX, idx, idx, idx});

	// Counter
	m_ObjectCount++;
}

	// Set object vars -----------------------------------
	object->EngineInstance = this;
	object->EngineIndexesData.Set(m_ObjectLocationData, idx);
	
	object->XPosition.Set(m_XPositions, idx);
	object->YPosition.Set(m_YPositions, idx);

// Removes an object (the index passed is it's index in the location data)
// Uses swap and remove for O(1) speeds
template <ObjectType ObjectType_>
void Engine::RemoveObjectFn(ObjectID _id) {
	ObjectLocation<ObjectType_>* location = nullptr;
	ObjectData<ObjectType_>* data = nullptr;
	if constexpr (ObjectType_ == ObjectType::Dynamic) {
		location = &m_DynamicObjectLocations[idx];
		data = &m_DynamicData;
	}
	else if constexpr (ObjectType_ == ObjectType::Static) {
		location = &m_StaticObjectLocations[idx];
		data = &m_StaticData;
	}



	// Swap the object's data with the last index in the vectors
	uint32_t lastIdx = data->XPositions.size() - 1;
	if (idx != lastIdx) {
		std::swap(data->XPositions[idx], data->XPositions[lastIdx]); // X position
		std::swap(data->YPositions[idx], data->YPositions[lastIdx]); // Y position

		if constexpr (ObjectType_ == ObjectType::Dynamic) {
			std::swap(data->XVelocities[idx], data->XVelocities[lastIdx]); // X velocity
			std::swap(data->YVelocities[idx], data->YVelocities[lastIdx]); // Y velocity
		}

		std::swap(data->FrameNumbers[idx], data->FrameNumbers[lastIdx]); // Frame number
		std::swap(data->AnimationNumbers[idx], data->AnimationNumbers[lastIdx]); // Animation number
	}

	// Resize all vectors to remove the last index
	uint32_t newSize = lastIdx;
	data.XPositions.resize(newSize);
	data.YPositions.resize(newSize);
	if (location.type == ObjectType::Dynamic) {
		data.XVelocities.resize(newSize);
		data.YVelocities.resize(newSize);
	}
	data.FrameNumbers.resize(newSize);
	data.AnimationNumbers.resize(newSize);
}



void Engine::RegisterCollisionRect(Rect& rect, GameObject* object) 
{
	uint32_t idx = m_CollisionRectangles.size();
	object->EngineIndexesData.get().collisionRect = idx;
	object->CollisionRect.Set(m_CollisionRectangles, idx);
	m_CollisionRectangles.push_back(rect);
}

