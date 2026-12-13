# API Reference

Everything is in the global namespace (a `Blokk` namespace is planned; see [Roadmap](Roadmap.md)). Include `<BlokkLite.hpp>`.

## Contents
- [Types](#types)
- [Engine](#engine)
- [GameObject](#gameobject)
- [Function pointer types](#function-pointer-types)
- [Internal types](#internal-types)

---

## Types

### `vec2`
```cpp
struct vec2 {
    float x, y;
    bool operator==(const vec2&) const;   // exact float comparison
    void operator+=(const vec2);
};
```
A 2D float vector, used for positions and velocities. Velocity is in **pixels per second**.

### `Rect`
```cpp
struct Rect {
    float x, y;   // offset of the hitbox's top-left corner from the object's position
    float w, h;   // width and height
};
```
Used for hitboxes. `x`/`y` are offsets, not world coordinates.

### `ObjectCreationData`
```cpp
struct ObjectCreationData {
    const vec2 position = { 0, 0 };
    const vec2 velocity = { 0, 0 };
    const uint32_t frameNumber = UINT32_MAX;
    const std::string animationName{ };
};
```
Starting state of a new object. Use designated initializers **in this order**. `animationName` may be empty (no animation). An unknown name is treated as "no animation".

### `Handle<Container>`
```cpp
template <typename Container>
struct Handle {
    Container* data;  uint32_t idx;
    void Set(Container&, uint32_t);   void SetIdx(uint32_t);
    bool IsValid();                   // data != nullptr && idx != UINT32_MAX
    auto& get() const;                // (*data)[idx]
};
```
Internal: a reference to one element of an engine array. Most users never touch it.

---

## Engine

The central manager. Owns object data, animations and sounds.

```cpp
Engine engine{};
```

### Lifetime

| Member | Description |
|---|---|
| `Engine()` | Starts the audio engine and registers itself as the active engine. Throws `std::runtime_error` if audio can't start. |
| `~Engine()` | Unloads sounds and animations and shuts the audio engine down. |

Only one `Engine` should exist. Copying or moving it isn't allowed, though creating a new one can make your game have bugs. More specifically, objects created before the creation of the new engine will have their data stored in the old engine **but still try to communicate with the new engine**, leading to sync issues.

### Frame

The function signature is:
```cpp
void ExecuteFrame();
```

The function runs one full frame, which includes:
* Running object update functions
* Updating dynamic object positions (using their velocities)
* Running collisions and calling object collision callbacks
* Rendering all objects

### Sounds

| Member | Description |
|---|---|
| `void LoadSound(const std::filesystem::path& path, const std::string& name, uint32_t maxConcurrentInstances = 1)` | Decodes the file and creates a pool of `maxConcurrentInstances` copies. Does nothing if `name` already exists or the count is 0. Throws if the file can't be loaded. |
| `void PlaySoundEffect(const std::string& name, float volume = 100.0f)` | Plays the next instance in the pool, restarting it. `volume` is a percentage (100 = normal). Throws if `name` isn't loaded. |
| `void StopSound(const std::string& name)` | Stops all instances of the sound. Unknown names are ignored. |
| `void ClearSounds()` | Unloads all sounds. Called automatically by the destructor. |

> In `LoadSound(...)`, the 'maxConcurrentInstances' parameter represents the number of instances of the sound that can be playing at the same time. Once the limit has been reached, the first instance restarts and plays again. Setting it to `1` results in not being able to play is more than once without it restarting.

### Animations

Must be called after `InitWindow()` (textures need the OpenGL context).

| Member | Description |
|---|---|
| `void CreateAnimation(const std::vector<std::filesystem::path>& paths, const std::string& name)` | Creates an animation and loads every file as a frame, in order. Does nothing if `name` exists. Throws if the window isn't ready or a file fails (nothing is left half-created). |
| `void CreateEmptyAnimation(const std::string& name)` | Creates an animation with no frames. Does nothing if `name` exists. |
| `void AddAnimationFrame(const std::string& name, const std::filesystem::path& path)` | Loads a file and appends it as the last frame. Throws if the animation doesn't exist, the window isn't ready, or the file fails. |
| `void ClearAnimations()` | Unloads all frames and removes all animations. Objects using them must be given a new animation. Called automatically by the destructor. |
| `uint32_t GetAnimationIndex(const std::string& name) const` | Index of the animation, or `UINT32_MAX` if there is none. |
| `uint32_t GetAnimationFrameCount(uint32_t animationIndex) const` | Number of frames, or 0 if the index is invalid. |
| `const std::vector<std::vector<Texture2D>>& GetAnimations() const` | Read-only access to all loaded frames (raylib textures). |

---

## GameObject

A handle to one object stored in the engine. Subclass it to attach behavior.

```cpp
GameObject(ObjectCreationData& creationData);
```

It takes the parameter of a struct:
```cpp
// Object's starting values, can be changed
struct ObjectCreationData {
	const ObjectType type = ObjectType::Dynamic; // Object type
	const vec2 position = { 0, 0 }; // Position
	const vec2 velocity = { 0, 0 }; // Velocity
	const uint32_t frameNumber = 0; // Frame Number 
	const std::string animationName{ }; // Animation Name
};
```

> Note that when creating a static object, setting the velocity isn't required as it isn't used.

Automatically registers the object and cleans itself up on destruction with the active engine. The `Engine` must exist first or else the object will throw an error.


### Position and velocity

| Member | Description |
|---|---|
| `void SetPosition(vec2 pos)` | Sets the position (top-left of the sprite, pixels). |
| `vec2 GetPosition()` | Current position. |
| `void SetVelocity(vec2 vel)` | Sets the velocity in pixels per second. |
| `vec2 GetVelocity()` | Current velocity. |

### Collision

| Member | Description |
|---|---|
| `void SetCollisionRect(Rect& rect)` | Gives the object a hitbox. Updates the hitbox if one already exists. |
| `void SetCollisionFunction(CollisionFunctionPtr func)` | Sets the callback run when this object collides. Pass `nullptr` to clear. |
| `void RunCollisionFunction(GameObject* obj)` | Called by the engine. Runs the collision callback with the other object. |

### Animation

| Member | Description |
|---|---|
| `void SetAnimation(const std::string& name)` | Selects an animation by name. Throws `std::runtime_error` if it doesn't exist. Resets to frame 0 if the current frame is out of range. |
| `void SetFrameNumber(uint32_t num)` | Sets the frame. Ignored if the frame doesn't exist in the current animation. |

---

### User-defined callbacks

There are 3 object callbacks the user can define:
* Update - Runs every frame
* StaticCollision - Runs when colliding with a static object
* DynamicCollision - Runs when colliding with a dynamic object

```cpp
template <ObjectType Type>
	requires RegisteredObjectTypes<Type>
class GameObject
{

using UpdateFunctionPtr = void(*)(GameObject<Type>& self, float delta);
using StaticCollisionFunctionPtr = void(*)(GameObject<Type>& self, GameObject<ObjectType::Static>& Object);
using DynamicCollisionFunctionPtr = void(*)(GameObject<Type>& self, GameObject<ObjectType::Dynamic>& Object);
```

The `self` parameter is the object that the function is being called on, allowing the user to access public variables inside the functions without messy templates.
Defining them:

```cpp
void PlayerUpdate(GameObject<ObjectType::Dynamic>& self, float delta) {
    vec2 pos = self.GetPosition();
    pos.x += 180.0f * delta;
    self.SetPosition(pos);
}

void EnemyUpdate(GameObject<ObjectType::Dynamic>& self, float delta) {
    self.SetVelocity({ -60.0f, self.GetVelocity().y });
}

void PlayerHitStatic(GameObject<ObjectType::Dynamic>& self, GameObject<ObjectType::Static>& wall) {
    self.SetVelocity({ 0.0f, 0.0f });
}

void PlayerHitDynamic(GameObject<ObjectType::Dynamic>& self, GameObject<ObjectType::Dynamic>& other) {
    if (other.GetGroup() == "Hazard") {
        // handle hazard hit
    }
}
```

And then, setting them:
```cpp
player->SetUpdateFunction(PlayerUpdate);
player->SetStaticCollisionFunction(PlayerHitStatic);
player->SetDynamicCollisionFunction(PlayerHitDynamic);

enemy->SetUpdateFunction(EnemyUpdate);
```

> Note that **static objects can't have static collision functions set** because static objects can't collide with eachother.

### Custom Data

GameObjects have the ability to store custom data. 
Store data using:
```cpp
template <typename T>
inline void SetCustomData(const T& _data)
```

Retrieve data using:
```cpp
template <typename T>
[[nodiscard]] inline T* GetCustomData() const;
```

And delete data (optional) using:
```cpp
template <typename T>
inline void DeleteCustomData();
```
> Note: The GameObject automatically deletes the data when it is destroyed.

---

## Internal types

These are public in the headers but intended for engine internals.

### `ObjectIndexesData`
See [Architecture §3](Architecture.md#index-table).

### `AnimationData`
```cpp
struct AnimationData { ObjectID AnimationNumber; ObjectID FrameNumber; };
```

### `CoordinateTree2D<Type>`
A grid-keyed container used for collision chunks: a vector of groups plus a hash map from `vec2` chunk coordinates to group index.

| Member | Description |
|---|---|
| `void CreateNewGroup(vec2 coords)` / `(vec2, std::vector<Type>)` | Creates a group at the coordinates (optionally with items). |
| `void AddItem(const vec2& coords, Type val)` / `AddItem(uint32_t groupIdx, Type val)` | Adds an item to a group, reusing a freed slot if available. |
| `void AddItems(const vec2& coords, const std::vector<Type>&)` | Adds several items. |
| `std::vector<Type>& GetGroup(uint32_t groupIdx)` / `GetGroup(vec2 coords)` | The items of a group (a shared empty vector if it doesn't exist). |
| `Type& GetItem(const vec2& coords, uint32_t idx)` | One item. |
| `uint32_t GetIndexOfGroup(const vec2& coords)` | Group index or `UINT32_MAX`. |
| `bool Contains(vec2 coords)` | Does the group exist. |
| `void RemoveItem(const vec2& coords, uint32_t idx)` / `RemoveItemFromGroup(uint32_t groupIdx, uint32_t idx)` | Marks a slot free for reuse. |
| `const auto& GetGroupMap()` | The coordinate → group-index map. |
| `void Clear()` | Removes all groups. |

---

## Conventions

| Topic | Convention |
|---|---|
| Units | Pixels; velocity in pixels per second; delta time in seconds |
| Origin | Top-left of the window, Y increases downward (raylib) |
| Object position | Top-left of the sprite |
| Hitbox | `Rect` offset and size relative to the object position |
| Errors | `std::runtime_error` |
| Threading | Single-threaded; call from the main thread |
