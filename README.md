
# 🌌 Eclipse — Raycasting Engine

<p align="center">
  <strong>A from-scratch pseudo-3D raycasting engine built with C++ and SFML, available on Windows and Android.</strong>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-17-blue?style=for-the-badge&logo=cplusplus">
  <img src="https://img.shields.io/badge/License-MIT-yellow?style=for-the-badge">
  <img src="https://img.shields.io/badge/SFML-2.6.2-green?style=for-the-badge">
  <img src="https://img.shields.io/badge/Rendering-Raycasting-purple?style=for-the-badge">
  <img src="https://img.shields.io/badge/Windows-Supported-0078D6?style=for-the-badge&logo=windows">
  <img src="https://img.shields.io/badge/Android-ARM64-3DDC84?style=for-the-badge&logo=android">
  <img src="https://img.shields.io/badge/Status-Playable-success?style=for-the-badge">
</p>

<p align="center">
  <a href="https://github.com/tanmaypsb/Eclipse/releases">
    <img src="https://img.shields.io/badge/Android-GitHub%20Releases-3DDC84?style=for-the-badge&logo=android&logoColor=white">
  </a>
</p>

---

<p align="center">
  <a href="https://github.com/tanmaypsb/Eclipse/releases/download/v1.0.0-android/eclipse.apk">
    <img src="https://img.shields.io/badge/Download%20APK-4.01%20MB-brightgreen?style=for-the-badge&logo=android&logoColor=white" alt="Download Eclipse APK">
  </a>
</p>

<p align="center">
  Android 6.0+ | ARM64 | Free
</p>

## 📖 Overview

**Eclipse** is a pseudo-3D raycasting engine built from scratch in **C++** using **SFML**.

The project explores the fundamental rendering techniques behind early first-person 3D games by representing the world as a 2D environment and using raycasting to create a real-time pseudo-3D perspective.

Originally developed as a desktop application, Eclipse has been successfully ported to Android using the Android NDK, CMake, and native C++ integration, bringing its custom rendering engine and gameplay systems to mobile devices.

Instead of relying on an existing 3D game engine such as Unity or Unreal Engine, Eclipse implements the core rendering and gameplay logic directly, providing a practical exploration of:

- Raycasting and pseudo-3D rendering
- 2D vector mathematics
- Perspective projection
- Collision and environment interaction
- Texture mapping
- Real-time game loops
- Input handling
- Distance-based visual effects
- Interactive gameplay systems
- Native Android development
- Cross-platform C++ development
- Native dependency compilation and APK packaging

The project is intentionally scoped as a **raycasting engine and playable FPS prototype**, rather than a full-scale commercial game.

---

## 📑 Table of Contents

- [Platform Support](#-platform-support)
- [Android APK](#-android-apk)
- [Features](#-features)
- [How It Works](#-how-it-works)
- [Architecture](#-architecture)
- [Core Concepts](#-core-concepts)
- [Controls](#-controls)
- [Technology Stack](#-technology-stack)
- [Building & Running](#-building--running)
- [Project Structure](#-project-structure)
- [Testing & Validation](#-testing--validation)
- [Design Direction](#-design-direction)
- [Project Scope](#-project-scope)
- [What Eclipse Demonstrates](#-what-eclipse-demonstrates)
- [Known Limitations](#-known-limitations)
- [Project Status](#-project-status)
- [Third-Party Dependencies](#-third-party-dependencies)
- [Author](#-author)
- [License](#-license)

---

## 💻 Platform Support

| Platform | Architecture | Input | Status |
|----------|--------------|-------|--------|
| Windows | x86-64 | Keyboard & Mouse | Completed |
| Android | ARM64 (arm64-v8a) | Multitouch | Working Preview |
| Linux | Not validated | Keyboard & Mouse | Not officially supported |
| iOS | — | — | Not supported |

Both the desktop and Android editions implement the same fundamental raycasting and gameplay concepts.

The original desktop implementation is preserved independently of the Android port.

---

## 📱 Android APK

Eclipse has been successfully ported to Android as a native C++ application.

The Android edition runs the raycasting engine directly on the device without requiring a remote rendering server or an internet connection for gameplay.

### APK Information

| Property | Details |
|----------|---------|
| Application Name | Eclipse |
| Package Name | `com.tanmay.eclipse` |
| Release | v1.0.0 Android Preview |
| APK Size | Approximately 4 MB |
| Minimum Android Version | Android 6.0 (API 23) |
| Architecture | ARM64 (arm64-v8a) |
| Orientation | Landscape |
| Graphics API | OpenGL ES |
| Internet Required for Gameplay | No |
| Distribution | Standalone APK |
| Price | Free |

### Download

Android release packages will be available through GitHub Releases once public distribution preparation is complete.

<p align="center">
  <a href="https://github.com/tanmaypsb/Eclipse/releases">
    <img src="https://img.shields.io/badge/View%20Android%20Releases-3DDC84?style=for-the-badge&logo=android&logoColor=white">
  </a>
</p>

### Installation

Once the signed APK is published:

1. Open the GitHub Releases page.
2. Download the Android release APK.
3. Open the downloaded APK on your Android device.
4. If prompted, allow installation from the application used to open the APK.
5. Complete the installation.
6. Launch Eclipse from your application drawer.

Only download APK files from the official Eclipse repository.

### Android-Specific Features

- Native C++ game engine
- Landscape gameplay
- Virtual movement joystick
- Swipe-based camera rotation
- Simultaneous multitouch movement and camera controls
- On-screen firing controls
- On-screen environment interaction controls
- Real-time minimap
- Mobile-compatible rendering
- Application pause and resume handling
- Custom Eclipse launcher icon
- Standalone offline gameplay

### Compatibility

The Android edition has been successfully built, installed, and tested on a physical ARM64 Android device.

The current preview contains native libraries aligned for 4 KB memory pages. Compatibility with devices using 16 KB memory pages is not guaranteed.

Compatibility across all Android devices has not yet been validated.

---

## ✨ Features

### 🎯 Custom Raycasting Engine

- Custom raycasting implementation
- Real-time pseudo-3D wall rendering
- Perspective-based wall projection
- Distance-aware rendering
- Directional shading
- Native desktop and mobile rendering

### 🏙️ Interactive Environments

- Interactive sliding doors
- Smooth door animations
- Neon-themed environments
- Blue Neon, Orange Industrial, and Emerald Glass textures
- Collision-aware player movement
- Real-time environment interaction

### 🔫 Combat & Interaction

- First-person weapon rendering
- Mouse-based firing on desktop
- Touch-based firing on Android
- Point-of-impact particle effects
- Dynamic enemy / target spawning
- Interactive shooting mechanics

### 🗺️ Navigation

- Real-time 2D minimap
- Player position visualization
- Player orientation visualization
- Environment layout representation

### 🌫️ Visual Effects

- Distance-based fog
- Directional shading
- Neon-themed visual design
- Environment textures
- Particle effects

### 📱 Mobile Integration

- Native Android application integration
- ARM64 native library compilation
- Multitouch input processing
- Virtual joystick controls
- Mobile camera controls
- Android application lifecycle handling
- Signed release APK generation
- Automated SFML dependency setup

---

## 🧠 How It Works

At the core of Eclipse is the **raycasting algorithm**.

The world is represented as a 2D environment. Rays are projected from the player's position across the player's field of view. When a ray intersects a wall, the distance to that intersection is calculated and converted into a vertical wall slice on the screen.

Conceptually:

```text
                         WALL
                          │
                          │
                          │
              Ray         │
               ───────────►│
              /            │
             /             │
            /              │
           /               │
          /                │
       PLAYER
          │
          │
       Camera
```

The basic rendering pipeline is:

```text
Player Position
       │
       ▼
Generate Rays
       │
       ▼
Find Wall Intersection
       │
       ▼
Calculate Distance
       │
       ▼
Calculate Projected Wall Height
       │
       ▼
Apply Texture / Shading
       │
       ▼
Render Vertical Screen Slice
```

Repeating this process across the screen creates the illusion of a 3D first-person environment from a fundamentally 2D representation.

---

## 🏗️ Architecture

### Game Engine Architecture

Eclipse follows a lightweight real-time game architecture:

```text
                    ┌─────────────────┐
                    │   Input System  │
                    └────────┬────────┘
                             │
                             ▼
                    ┌─────────────────┐
                    │ Player / State  │
                    └────────┬────────┘
                             │
              ┌──────────────┼──────────────┐
              │              │              │
              ▼              ▼              ▼
        Movement       Interaction      Combat
              │              │              │
              └──────────────┼──────────────┘
                             ▼
                    ┌─────────────────┐
                    │  Raycast Engine │
                    └────────┬────────┘
                             │
                             ▼
                    ┌─────────────────┐
                    │ Wall / Texture  │
                    │    Rendering    │
                    └────────┬────────┘
                             │
                             ▼
                    ┌─────────────────┐
                    │   SFML Output   │
                    └─────────────────┘
```

The main loop continuously processes input, updates the game state, performs raycasting calculations, and renders the resulting scene through SFML.

### Cross-Platform Architecture

```mermaid
flowchart TD
    A[Eclipse Engine Concepts]

    A --> B[Windows Implementation]
    A --> C[Android Implementation]

    B --> D[Keyboard and Mouse]
    C --> E[Multitouch Controls]

    D --> F[Desktop C++ Game Loop]
    E --> G[Android C++ Game Loop]

    F --> H[SFML Desktop]
    G --> I[SFML Android]

    H --> J[Desktop Graphics]
    I --> K[OpenGL ES]

    J --> L[Windows Application]
    K --> M[Android APK]
```

The desktop and Android implementations are maintained as separate source files, allowing platform-specific input, rendering, and lifecycle behavior without modifying the original desktop implementation.

### Android Runtime Architecture

```mermaid
flowchart TD
    A[Android Operating System]
    A --> B[NativeActivity]
    B --> C[SFML Activity Loader]
    C --> D[Native C++ Application]
    D --> E[Multitouch Input]
    D --> F[Game State and Simulation]
    D --> G[Raycasting Renderer]
    E --> F
    F --> G
    G --> H[SFML Graphics]
    H --> I[OpenGL ES and EGL]
    I --> J[Android Display]
```

### Android Build Pipeline

```mermaid
flowchart TD
    A[Eclipse Source Code]
    B[Pinned SFML 2.6.2 Source]

    B --> C[PowerShell Dependency Setup]
    C --> D[Android NDK and CMake]
    D --> E[ARM64 SFML Libraries]

    A --> F[Native CMake Build]
    E --> F

    F --> G[Native Eclipse Library]
    G --> H[Gradle APK Packaging]
    H --> I[Debug APK]
    H --> J[Release Build and Signing]
    J --> K[Signed Release APK]
    K --> L[Physical Android Device]
```

The Android build pipeline uses pinned dependency versions and an automated setup script to compile SFML for the ARM64 Android architecture.

Generated native dependencies are excluded from version control and can be recreated using the setup script.

---

## 🔬 Core Concepts

### Raycasting

Rays are projected from the player's viewpoint into the 2D environment to determine which surfaces are visible.

### Perspective Projection

The distance between the player and a wall intersection determines the projected height of the wall on screen, creating the pseudo-3D effect.

### Texture Mapping

Different wall textures are used to give surfaces distinct materials and visual identities.

### Collision

Player movement takes the environment into account to prevent movement through solid walls and objects.

### Environment Interaction

Interactive objects such as sliding doors can change state during gameplay.

### Distance Effects

Distance calculations are also used to create atmospheric effects such as fog and depth-based shading.

### Real-Time Game Loop

Input, simulation, interaction, raycasting, and rendering are continuously processed within the real-time game loop.

### Multitouch Input

The Android implementation processes multiple touch inputs, allowing the player to move and rotate the camera simultaneously.

### Native Android Integration

The Android edition uses the Android NDK and NativeActivity integration to execute the C++ game engine as native code rather than rewriting the rendering engine in Java or Kotlin.

### Cross-Compilation

SFML and the Eclipse Android implementation are compiled on a Windows development environment for the ARM64 Android target architecture.

---

## 🎮 Controls

### Desktop Controls

| Key | Action |
|-----|--------|
| `W` | Move Forward |
| `S` | Move Backward |
| `A` | Rotate Left |
| `D` | Rotate Right |
| Mouse Movement | Camera Rotation |
| `E` | Open / Close Doors |
| `Left Click` | Fire Weapon |

### Android Controls

| Control | Action |
|---------|--------|
| Virtual Joystick | Player Movement |
| Screen Swipe | Camera Rotation |
| Fire Button | Fire Weapon |
| Interaction Button | Open / Close Doors |
| Joystick + Swipe | Simultaneous Movement and Camera Rotation |

The Android edition is designed to be played in landscape orientation.

---

## 🛠️ Technology Stack

### Core Engine

| Technology | Purpose |
|------------|---------|
| **C++17** | Core engine and gameplay implementation |
| **SFML 2.6+** | Windowing, graphics, input and rendering |
| **Raycasting** | Pseudo-3D rendering |
| **2D Vector Mathematics** | Movement, direction and spatial calculations |
| **Texture Rendering** | Environment visualization |
| **Real-Time Game Loop** | Simulation and rendering |

### Android Development

| Technology | Purpose |
|------------|---------|
| **Android Studio** | Android development environment |
| **Android SDK** | Android platform development |
| **Android NDK r27c** | Native C/C++ cross-compilation |
| **SFML 2.6.2** | Native graphics, windowing and input |
| **CMake 3.22.1** | Native build configuration |
| **Ninja** | Native build execution |
| **Gradle** | Android application build and packaging |
| **Kotlin DSL** | Gradle build configuration |
| **JNI / NativeActivity** | Native Android application integration |
| **OpenGL ES** | Mobile graphics rendering |
| **EGL** | Native graphics context integration |
| **ADB** | Device installation and debugging |
| **PowerShell** | Automated dependency setup |
| **APK Signing** | Signed Android release generation |
| **Git & GitHub** | Version control and release management |

---

## ⚙️ Building & Running

### 1. Desktop Edition

#### Prerequisites

- GCC / MinGW
- C++17 or higher
- SFML 2.6+
- Arial font available through the configured font path

#### Clone the Repository

```bash
git clone https://github.com/tanmaypsb/Eclipse.git
cd Eclipse
```

#### Compile

Example using MinGW:

```bash
g++ gamedev.cpp -o eclipse \
    -I"path/to/SFML/include" \
    -L"path/to/SFML/lib" \
    -lsfml-graphics \
    -lsfml-window \
    -lsfml-system
```

#### Run

```bash
./eclipse
```

> Update the SFML include and library paths according to your local installation. Ensure that any required SFML runtime libraries are available to the executable.

---

### 2. Android Edition

The following build instructions target a Windows development environment.

#### Prerequisites

Install the following tools:

| Component | Required Version |
|-----------|------------------|
| Android Studio | Compatible with the project Gradle configuration |
| Android SDK Platform | API 37 |
| Android NDK | 27.2.12479018 |
| CMake | 3.22.1 |
| Android Platform Tools | Installed |
| Git | Installed |
| Windows PowerShell | Installed |

The required Android SDK components can be installed through Android Studio's SDK Manager.

#### Step 1 — Clone the Repository

```powershell
git clone https://github.com/tanmaypsb/Eclipse.git
cd Eclipse
```

#### Step 2 — Build SFML Dependencies

Run the automated dependency setup script:

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File ".\android\scripts\setup-sfml.ps1"
```

The script:

- Retrieves the pinned SFML 2.6.2 source.
- Verifies the expected source revision.
- Locates the required Android NDK and CMake installation.
- Configures SFML for the ARM64 Android architecture.
- Compiles the required native libraries.
- Copies the required headers and libraries into the Android project.
- Prepares the native dependencies for APK packaging.

Generated dependencies are intentionally excluded from Git version control.

#### Step 3 — Build the Debug APK

```powershell
cd android
.\gradlew.bat assembleDebug
```

The generated APK will be available at:

```text
android/app/build/outputs/apk/debug/app-debug.apk
```

#### Step 4 — Connect an Android Device

Enable Developer Options and USB Debugging on your Android device.

Connect the device to your computer using a USB data cable.

Verify the connection:

```powershell
adb devices
```

If ADB is not available in your system PATH, use the executable located in the Android SDK's `platform-tools` directory.

#### Step 5 — Install the APK

From the `android` directory:

```powershell
adb install -r ".\app\build\outputs\apk\debug\app-debug.apk"
```

Launch Eclipse from the device's application drawer.

### Building with Android Studio

Alternatively:

1. Clone the repository.
2. Run the SFML dependency setup script.
3. Open the `android` directory in Android Studio.
4. Allow Gradle synchronization to complete.
5. Connect a compatible Android device.
6. Select the device.
7. Run the application.

### Building a Signed Release APK

To generate a signed release APK:

1. Open the Android project in Android Studio.
2. Navigate to **Build → Generate Signed App Bundle or APK**.
3. Select **APK**.
4. Configure your release signing keystore.
5. Select the release build variant.
6. Generate the signed APK.

Release signing keys and generated release packages are not intended to be committed to the source repository.

---

## 📁 Project Structure

```text
Eclipse/
│
├── gamedev.cpp                     # Original desktop implementation
├── arial.ttf                       # Desktop font resource
├── .gitignore
├── README.md
│
└── android/
    │
    ├── app/
    │   ├── build.gradle.kts         # Android application configuration
    │   │
    │   └── src/
    │       └── main/
    │           │
    │           ├── AndroidManifest.xml
    │           │
    │           ├── cpp/
    │           │   ├── gamedev-android.cpp
    │           │   ├── native-lib.cpp
    │           │   ├── CMakeLists.txt
    │           │   └── third_party/  # Generated SFML dependencies
    │           │
    │           ├── assets/
    │           │   ├── tuffy.ttf
    │           │   └── FONT-LICENSE.md
    │           │
    │           ├── java/
    │           ├── jniLibs/         # Generated native dependencies
    │           └── res/             # Android application resources
    │
    ├── scripts/
    │   └── setup-sfml.ps1           # Automated SFML setup
    │
    ├── gradle/
    ├── gradlew
    ├── gradlew.bat
    ├── build.gradle.kts
    ├── settings.gradle.kts
    ├── gradle.properties
    └── eclipse-icon.xml            # Launcher icon source
```

The implementation is intentionally compact so that the underlying rendering and gameplay logic remains directly accessible instead of being hidden behind a large engine framework.

The original desktop implementation and Android-specific implementation are maintained separately.

Generated dependencies, build outputs, APK files, and private signing keys are excluded from version control.

---

## 🧪 Testing & Validation

### Android Functional Testing

The Android debug build was installed and tested on a physical Android device.

| Test | Result |
|------|--------|
| Native application startup | Pass |
| Main menu rendering | Pass |
| Pseudo-3D environment rendering | Pass |
| Virtual joystick movement | Pass |
| Swipe-based camera rotation | Pass |
| Simultaneous movement and camera rotation | Pass |
| Weapon firing | Pass |
| Door opening and closing | Pass |
| Real-time minimap | Pass |
| Application pause and resume | Pass |

### Build Validation

| Validation | Result |
|------------|--------|
| SFML ARM64 cross-compilation | Pass |
| Native C++ compilation | Pass |
| Gradle debug APK build | Pass |
| Native library packaging | Pass |
| Physical-device APK installation | Pass |
| Custom launcher icon integration | Pass |
| Signed release APK generation | Pass |
| APK signature verification | Pass |
| Signed release APK launch | Pass |
| 16 KB native memory-page compatibility | Pending |

The signed release APK was successfully installed and launched on a physical Android device.

These results represent development-stage functional validation, not comprehensive device compatibility testing or formal performance benchmarking.

---

## 🎨 Design Direction

Eclipse follows a **cyberpunk / neon laboratory** aesthetic.

The visual direction combines:

- Dark environments
- Neon-colored materials
- Industrial-inspired textures
- Atmospheric fog
- Interactive doors
- First-person weapon rendering
- Retro pseudo-3D visuals

The aesthetic complements the project's focus on recreating classic FPS rendering techniques with a modern visual identity.

The Android edition also features custom lunar-eclipse-inspired launcher branding.

---

## 📌 Project Scope

Eclipse was intentionally designed as a **raycasting engine and playable prototype**.

The goal was not to build a complete commercial FPS, but to implement the core systems required to create a functional pseudo-3D first-person environment and explore native cross-platform development.

### Desktop Engine Milestone

- [x] Custom raycasting renderer
- [x] Pseudo-3D wall projection
- [x] Player movement
- [x] Player rotation
- [x] Collision handling
- [x] Interactive sliding doors
- [x] Door animations
- [x] Multiple environment textures
- [x] Weapon rendering
- [x] Firing system
- [x] Particle effects
- [x] Dynamic target spawning
- [x] Distance-based fog
- [x] Directional shading
- [x] 2D minimap
- [x] Cyberpunk visual direction
- [x] Playable FPS prototype

### Android Port Milestone

- [x] Android development environment
- [x] Android NDK integration
- [x] SFML ARM64 cross-compilation
- [x] Native Android application foundation
- [x] Native rendering validation
- [x] Raycasting engine port
- [x] Mobile-compatible rendering
- [x] Virtual joystick implementation
- [x] Multitouch input processing
- [x] Touch-based camera controls
- [x] Mobile firing controls
- [x] Mobile interaction controls
- [x] Android lifecycle handling
- [x] Automated dependency setup
- [x] Physical-device gameplay testing
- [x] Custom launcher branding
- [x] Signed release APK generation
- [x] APK signature verification
- [x] Signed APK installation and launch

### Future Improvements

- [ ] Native 16 KB memory-page compatibility
- [ ] Additional Android device testing
- [ ] Native dependency optimization
- [ ] Public APK distribution preparation
- [ ] Optional performance profiling and benchmarking

The core desktop engine and Android port have reached their intended functional milestones.

Future improvements are optional extensions rather than requirements for the current playable prototype.

---

## 📚 What Eclipse Demonstrates

### Graphics & Engine Development

- C++ game programming
- Real-time rendering
- Raycasting algorithms
- Computational geometry
- Vector mathematics
- Perspective projection
- Collision handling
- Texture rendering
- Input processing
- Game-loop architecture
- Interactive systems
- Real-time visual effects

### Native Mobile Development

- Porting an existing C++ application to Android
- Native Android application integration
- Android NDK development
- JNI and NativeActivity integration
- Multitouch input processing
- Platform-specific rendering adaptation
- Android application lifecycle handling
- Physical-device debugging

### Build Engineering & Software Distribution

- Cross-compilation for ARM64
- Native shared and static libraries
- CMake build configuration
- Gradle application packaging
- Automated dependency setup
- Dependency version pinning
- Git branch-based development
- APK generation and signing
- Native binary compatibility analysis
- Release preparation

The project was built to understand the fundamentals of rendering, game-engine development, native mobile development, and cross-platform software engineering at a lower level rather than relying on a pre-existing 3D game engine.

---

## ⚠️ Known Limitations

Eclipse is an experimental raycasting engine and playable prototype.

Current limitations include:

- Pseudo-3D rendering rather than a fully polygonal 3D engine.
- Android support is currently limited to ARM64 devices.
- Native 16 KB memory-page compatibility has not been established.
- Android testing has been performed on a limited number of physical devices.
- Comprehensive performance benchmarking has not been conducted.
- Audio and networking dependencies are bundled in the current Android build but are not used by gameplay.
- Linux and iOS are not officially supported.
- The project does not aim to provide a complete commercial FPS experience.

---

## 🚀 Project Status

### Desktop Edition — Completed

Eclipse has reached its intended scope as a standalone raycasting engine and playable pseudo-3D FPS prototype.

### Android Edition — v1.0.0 Preview

The Android port has successfully reached its functional milestone, including native rendering, multitouch gameplay, physical-device testing, and signed APK generation.

| Milestone | Status |
|-----------|--------|
| Desktop Raycasting Engine | Completed |
| Desktop FPS Prototype | Completed |
| Android Native Integration | Completed |
| Android Gameplay Port | Completed |
| Android Physical-Device Testing | Completed for tested device |
| Signed Android APK | Generated and verified |
| Public Android Distribution | Pending release preparation |

Future experimentation may extend the engine, improve compatibility, or introduce additional gameplay features.

---

## 📦 Third-Party Dependencies

Eclipse uses the following third-party technologies and libraries.

| Dependency | Purpose |
|------------|---------|
| [SFML](https://github.com/SFML/SFML) | Graphics, windowing and input |
| [OpenAL Soft](https://github.com/kcat/openal-soft) | Bundled audio dependency |
| [FreeType](https://freetype.org/) | Font rendering |
| [FLAC](https://xiph.org/flac/) | Bundled audio dependency |
| [Ogg](https://xiph.org/ogg/) | Bundled audio dependency |
| [Vorbis](https://xiph.org/vorbis/) | Bundled audio dependency |
| Android NDK Runtime | Native C++ runtime support |
| Android Build Dependencies | Application integration and packaging |

The Android build uses SFML 2.6.2 and its associated native dependencies.

The Android edition uses the **Tuffy** font by Thatcher Ulrich, released into the public domain. Font attribution information is included in the Android assets directory.

Third-party components remain subject to their respective copyright and licensing terms.

The public APK release requires completion of the applicable third-party redistribution requirements.

---

## 👤 Author

### Tanmay Pratap Singh

Built as a personal C++ graphics, game-engine development, and native Android engineering project.

<p>
  <a href="https://github.com/tanmaypsb">
    <img src="https://img.shields.io/badge/GitHub-tanmaypsb-181717?style=for-the-badge&logo=github">
  </a>
</p>

---


## 📜 License

The original Eclipse source code is licensed under the [MIT License](LICENSE).

Copyright © 2026 Tanmay Pratap Singh.

Eclipse is free to use, modify, and redistribute under the terms of the MIT License.

Third-party libraries, fonts, and other dependencies remain subject to their respective copyright and licensing terms.
