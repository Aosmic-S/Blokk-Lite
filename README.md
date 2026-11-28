# Blokk-Lite
Blokk Lite is a beginner friendly 2D game engine designed for ease of use. It is being developed in C++ 20, and is currently in an early stage. 

Blokk Lite is designed to use, only having a few functions for each system. For example, sing sounds is made extremely simple as there is only a `LoadSound`, a `PlaySoundEffect`, a `StopSound` and a `ClearSounds` function. It is made to expose the least amount of complexity to the user while still giving the user lots they can do with the engine.

## Features
- **Data-Oriented Design:** Position updates and chunk collision processing is optimized with SIMD (`xsimd`).
- **Spatial Partitioning:** Efficient 2D coordinate tree chunking for fast collision handling.
- **Audio Subsystem:** Sound pooling and concurrent instance management powered by `miniaudio`.
- **Animation Pipeline:** Multi-frame texture animation tracking.
- **Raylib Integration:** Clean wrapper around Raylib rendering windows and textures.

## Example Usage

Blokk Lite is designed to be used with `raylib`, an easy to use game library. Raylib's functions are extremely easy to understand and simple.

Blokk Lite also keeps things clean and straightforward. The engine is the core manager of everything-From sounds to animations to rendering. Only a few (maybe only one) function is needed for a majority of things in the engine.

Including the engine is extremely easy:

```cpp
#include <BlokkLite.hpp>
```

Setting up a sound and updating objects takes just a few lines:

```cpp
// Load and play a sound effect easily
engine.LoadSound("assets/jump.wav", "jump_sound", 4);
engine.PlaySoundEffect("jump_sound", 80.0f);
```

And letting the engine do all its calculations is just a single function on the game loop:

```cpp
engine.ExecuteFrame()
```

## Roadmap

In the future, Blokk Lite is going to develop into a more robust, optimized engine with more features, while still maintaining it's easy to use stature. The engine will develop to improve performance, add new features, and clean up designs. 

It is currently in it's v0.1, and example projects are being made to test and benchmark the engine. The next steps for v0.2 could include:
* A multithreading system
* Improvements to the collisions system
* Design improvements
* A better rendering system
* A visual editor

## Liscensing

The engine is liscenced under MIT. 
For more info about it, check [here](LICENSE)


