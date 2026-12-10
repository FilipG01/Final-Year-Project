# Zombie Survival FYP

## Prerequisites

The following software is required to compile and run the project:

- Windows 11 (64-bit)
- Epic Games Launcher
- Unreal Engine 5.8
- Visual Studio 2022
- Git

JetBrains Rider is the IDE used during development but is not required
to compile or run the project.

## Visual Studio Configuration

When installing Visual Studio 2022, select the following workloads
through the Visual Studio Installer:

- Game development with C++
- Desktop development with C++

Ensure the following individual components are installed:

- MSVC v143 C++ build tools (x64/x86)
- Windows 11 SDK
- Visual Studio Tools for Unreal Engine
- .NET SDK

## Project Setup

1. Clone the GitHub repository or download and extract the repository
   as a ZIP file.

2. Navigate to the root directory containing
   `ZombieSurvivalFYP.uproject`.

3. Right-click `ZombieSurvivalFYP.uproject` and select
   "Generate Visual Studio project files".

4. Open the generated `.sln` file in Visual Studio.

5. Set the build configuration to:
   - Configuration: Development Editor
   - Platform: Win64

6. Build the project using Build > Build Solution.

7. Open `ZombieSurvivalFYP.uproject` to launch the Unreal Engine Editor.

8. Open the developer testing map and press Play to begin testing.

## Gameplay Controls

| Input | Action |
|-------|--------|
| W, A, S, D | Movement |
| Mouse | Camera movement |
| Space | Jump |
| Left Shift | Sprint |
| Left Mouse Button | Fire weapon |
| R | Reload weapon |
| Z | Toggle developer menu |

## Developer Testing

The developer menu can be accessed by pressing Z during gameplay.

The menu provides functionality for:

- Enabling enemy spawning through the player's fire input.
- Removing all spawned enemy instances.
