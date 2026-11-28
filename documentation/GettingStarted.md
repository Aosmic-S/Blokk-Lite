# Getting Started

## 1. Requirements

| Requirement | Version |
|---|---|
| C++ compiler | C++20 with `<format>`: GCC 13+, Clang 17+, MSVC 2019 16.10+ |
| CMake | 3.15 or newer |
| Git | Any recent version (dependencies are submodules) |
| Graphics | OpenGL-capable GPU/driver (required by raylib) |

On Linux, raylib also needs its usual system packages (X11/Wayland, OpenGL, ALSA or similar). See the [raylib build notes](https://github.com/raysan5/raylib/wiki) for your distribution.

## 2. Get the code

Dependencies are Git submodules, so clone recursively:

```bash
git clone --recurse-submodules https://github.com/hammykat/Blokk-Lite.git
cd Blokk-Lite
```

If you already cloned without `--recurse-submodules`:

```bash
git submodule update --init --recursive
```

## 3. Build

```bash
cmake -S . -B build
cmake --build build --config Release
```

This builds raylib, xsimd and the `BlokkLite` static library.

> SIMD note: `xsimd` only uses instruction sets enabled at compile time. For AVX2, add `-mavx2` (GCC/Clang) or `/arch:AVX2` (MSVC) to your compile flags. Without it you get the baseline (SSE2 on x86-64).

## 4. Use Blokk Lite in your own project

Put Blokk Lite in your repo (as a submodule or a copy), then in your `CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.15)
project(MyGame)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(external/Blokk-Lite)

add_executable(MyGame main.cpp)
target_link_libraries(MyGame PRIVATE BlokkLite)   # also brings raylib and xsimd
```

In your code:

```cpp
#include <BlokkLite.hpp>
```

That one include gives you `Engine`, `GameObject`, the types, and raylib (`raylib.h`).

## 5. Your first program

```cpp
#include <BlokkLite.hpp>

int main() {
    // 1. Window FIRST. Textures and the OpenGL context need it.
    InitWindow(800, 450, "My Game");
    SetTargetFPS(60);

    // 2. Engine (only one may exist at a time)
    Engine engine{};

    // 3. Assets
    engine.CreateAnimation({ "assets/player_0.png", "assets/player_1.png" }, "Player");

    // 4. Objects
    ObjectCreationData data{
        .position      = { 100.0f, 100.0f },
        .velocity      = { 50.0f, 0.0f },     // pixels per second
        .frameNumber   = 0,
        .animationName = "Player"
    };
    GameObject player(data);

    // 5. Loop
    while (!WindowShouldClose()) {
        engine.ExecuteFrame();
    }

    CloseWindow();
}
```

Rules to remember:

1. Call `InitWindow()` **before** creating animations. Loading a texture without a window throws.
2. Create the `Engine` **before** any `GameObject`. Objects register themselves with the active engine.
3. Only **one** `Engine` should exist at a time.
4. Don't copy or move `Engine` or `GameObject` instances. The engine keeps pointers into them.
5. Shutdown order is safe either way: if the window is already closed when the `Engine` is destroyed, it skips unloading textures (the OpenGL context has already released them).

## 6. Project layout

```
Blokk-Lite/
├── include/BlokkLite.hpp      Public header (include this)
├── src/                       Engine implementation
│   ├── Engine.hpp             Engine class
│   ├── GameObject.hpp         GameObject class
│   ├── Types.hpp              vec2, Rect, Handle, ObjectCreationData
│   ├── coordinate_tree.hpp    CoordinateTree2D (chunk storage)
│   ├── Systems.cpp            Movement, collisions, animation, rendering
│   ├── ObjectHandling.cpp     Adding objects and collision rects
│   ├── Animation.cpp          Animation loading/storage
│   ├── Sound.cpp              Audio (miniaudio)
│   └── MiniaudioImpl.cpp      miniaudio implementation (kept separate on purpose)
├── vendor/                    raylib, xsimd, miniaudio, tsl
├── documentation/             These docs and Template.cpp
├── CMakeLists.txt
└── LICENSE
```

## 7. Next steps

- [Guides](Guides.md): objects, animation, sound, collisions
- [API Reference](API.md)
- [Known Issues](KnownIssues.md)
