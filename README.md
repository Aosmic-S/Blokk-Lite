             # Blokk Lite
![License: MIT](https://img.shields.io/badge/license-MIT-blue.svg)
![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C.svg)
![Status: early development](https://img.shields.io/badge/status-early%20development-orange.svg)
[![Discord](https://img.shields.io/badge/chat-Discord-5865F2.svg)](https://discord.gg/3HRxs3PWu)
Blokk Lite is a beginner-friendly **2D game engine** written in **C++20**. It keeps the API small (a handful of functions per system) while storing and processing game data in a fast, data-oriented way.

> **Status: early development (pre-release).** The API changes between commits. See [Known Issues](documentation/KnownIssues.md) before building a game on it.

## Features

| Area | What it does |
|---|---|
| **Data-oriented core** | Object positions and velocities live in Structure-of-Arrays vectors. Movement is processed with portable SIMD (`xsimd`). |
| **Collisions** | Axis-aligned box collision with per-object callbacks, accelerated by a 2D chunk grid (`CoordinateTree2D`). |
| **Animation** | Named animations made of image frames, loaded as raylib textures. |
| **Audio** | Sound effects with pooled, overlapping instances, via `miniaudio`. |
| **Rendering** | Drawn with raylib. You use raylib directly for the window, input and text. |
| **Small API** | `Engine` manages everything; `GameObject` is a handle to one object. |

## Quick look

```cpp
#include <BlokkLite.hpp>

class Player : public GameObject {
public:
    Player(ObjectCreationData& data) : GameObject(data) {
        SetUpdateFunction(static_cast<UpdateFunctionPtr>(&Player::Update));
    }
    void Update(float delta) {
        vec2 vel{ 0.0f, 0.0f };
        if (IsKeyDown(KEY_RIGHT)) vel.x += 200.0f;   // pixels per second
        if (IsKeyDown(KEY_LEFT))  vel.x -= 200.0f;
        SetVelocity(vel);
    }
};

int main() {
    InitWindow(800, 450, "Blokk Lite");   // raylib: window first
    SetTargetFPS(60);

    Engine engine{};                       // then the engine

    engine.CreateAnimation({ "assets/idle_0.png", "assets/idle_1.png" }, "Idle");
    engine.LoadSound("assets/jump.wav", "Jump", 4);

    ObjectCreationData data{ .position = { 400, 225 }, .frameNumber = 0, .animationName = "Idle" };
    Player player(data);

    Rect hitbox{ 0, 0, 32, 32 };
    player.SetCollisionRect(hitbox);

    while (!WindowShouldClose()) {
        engine.ExecuteFrame();             // update + collide + draw
    }
    CloseWindow();
}
```

(Designated initializers must follow member declaration order: `position`, `velocity`, `frameNumber`, `animationName`.)

## Documentation

| Page | Contents |
|---|---|
| [Getting Started](documentation/GettingStarted.md) | Requirements, cloning, building, using Blokk Lite in your CMake project |
| [Guides](documentation/Guides.md) | Step-by-step: objects, animation, sound, collisions, callbacks |
| [Architecture](documentation/Architecture.md) | How the engine works internally |
| [API Reference](documentation/API.md) | Every public class, function and type |
| [Known Issues](documentation/KnownIssues.md) | Current bugs and limitations |
| [Roadmap](documentation/Roadmap.md) | Planned versions |
| [Editor Design](documentation/EditorDesign.md) | Plan for an Unreal-style visual editor |
| [Contributing](CONTRIBUTING.md) | Branches, pull requests, code style |

## Requirements

- C++20 compiler with `<format>`: GCC 13+, Clang 17+, or MSVC 2019 16.10+
- CMake 3.15+
- Git (dependencies are submodules)
- A GPU/driver that supports OpenGL (raylib)

Platform support follows raylib (Windows, Linux, macOS). Blokk Lite has not been systematically tested on all of them yet.

## Dependencies

| Library | Use | Location |
|---|---|---|
| [raylib](https://github.com/raysan5/raylib) | Window, input, textures, drawing | `vendor/raylib` (submodule) |
| [xsimd](https://github.com/xtensor-stack/xsimd) | Portable SIMD | `vendor/xsimd` (submodule) |
| [miniaudio](https://miniaud.io) | Audio | `vendor/miniaudio` (vendored) |
| [tsl::robin_map](https://github.com/Tessil/robin-map) | Fast hash map | `vendor/tsl` (vendored) |

## License

MIT. See [LICENSE](LICENSE).
