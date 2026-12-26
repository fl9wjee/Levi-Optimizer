Full C++ Mod Example

This directory contains the original Full C++ Mod example from LeviLauncher Android 1.7.8.

It is included in Levi Optimizer as a reference for native mod development.

Purpose

The example is used to study:

- Native C++ mod registration.
- LeviLauncher mod API.
- CMake build configuration.
- Native Android library compilation.
- Mod configuration.
- Mod Menu integration.
- LeviPack packaging.

Build Requirements

- Android SDK
- Android NDK
- CMake
- Ninja
- C++20 compiler
- LeviLauncher Preloader SDK

Target Architecture

arm64-v8a

Project Files

full-cpp-mod/
├── .gitignore
├── CMakeLists.txt
├── README.md
├── build.ps1
├── manifest.json
└── src/
    ├── ExampleConfig.hpp
    ├── FullCppMod.cpp
    └── GenerateConfig.cpp

Levi Optimizer Development

This example is a starting point for developing Levi Optimizer.

The original example should remain unchanged until its API compatibility and build process have been verified.

Future development will replace the demonstration implementation with actual optimization functionality.

Important

This directory is not the finished Levi Optimizer mod.

All optimization features must be implemented and tested separately.