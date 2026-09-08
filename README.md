# 🌌 Eclipse — Raycasting Engine

<p align="center">
  <strong>A from-scratch pseudo-3D raycasting engine built with C++ and SFML.</strong>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-17-blue?style=for-the-badge&logo=cplusplus">
  <img src="https://img.shields.io/badge/SFML-2.6+-green?style=for-the-badge">
  <img src="https://img.shields.io/badge/Rendering-Raycasting-purple?style=for-the-badge">
  <img src="https://img.shields.io/badge/Status-Completed-success?style=for-the-badge">
</p>

---

## 📖 Overview

**Eclipse** is a pseudo-3D raycasting engine built from scratch in **C++** using **SFML**.

The project explores the fundamental rendering techniques behind early first-person 3D games by representing the world as a 2D environment and using raycasting to create a real-time pseudo-3D perspective.

Instead of relying on an existing 3D engine, Eclipse implements the core rendering and gameplay logic directly, providing a practical exploration of:

- Raycasting and pseudo-3D rendering
- 2D vector mathematics
- Perspective projection
- Collision and environment interaction
- Texture mapping
- Real-time game loops
- Input handling
- Distance-based visual effects
- Interactive gameplay systems

The project is intentionally scoped as a **raycasting engine and playable FPS prototype**, rather than a full-scale commercial game.

---

## ✨ Features

### 🎯 Custom Raycasting Engine

- Custom raycasting implementation
- Real-time pseudo-3D wall rendering
- Perspective-based wall projection
- Distance-aware rendering
- Directional shading

### 🏙️ Interactive Environments

- Interactive sliding doors
- Smooth door animations
- Neon-themed environments
- Blue Neon, Orange Industrial, and Emerald Glass textures
- Collision-aware player movement
- Real-time environment interaction

### 🔫 Combat & Interaction

- First-person weapon rendering
- Mouse-based firing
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

---

## 🎮 Controls

| Key | Action |
|-----|--------|
| `W` | Move Forward |
| `S` | Move Backward |
| `A` | Rotate Left |
| `D` | Rotate Right |
| `E` | Open / Close Doors |
| `Left Click` | Fire Weapon |

---

## 🛠️ Technology Stack

| Technology | Purpose |
|------------|---------|
| **C++17+** | Core engine and gameplay implementation |
| **SFML 2.6+** | Windowing, graphics, input and rendering |
| **Raycasting** | Pseudo-3D rendering |
| **2D Vector Mathematics** | Movement, direction and spatial calculations |
| **Texture Rendering** | Environment visualization |
| **Real-Time Game Loop** | Simulation and rendering |

---

## ⚙️ Building & Running

### Prerequisites

- GCC / MinGW
- C++17 or higher
- SFML 2.6+
- `arial.ttf`

The `arial.ttf` font should be available in the project root or through the system font path.

### Clone the Repository

```bash
git clone https://github.com/tanmay-psb/Eclipse.git
cd Eclipse
```

### Compile

Example using MinGW:

```bash
g++ gamedev.cpp -o eclipse \
    -I"path/to/SFML/include" \
    -L"path/to/SFML/lib" \
    -lsfml-graphics \
    -lsfml-window \
    -lsfml-system
```

### Run

```bash
./eclipse
```

> Update the SFML include and library paths according to your local installation.

---

## 📁 Project Structure

```text
Eclipse/
│
├── gamedev.cpp      # Core engine and gameplay implementation
├── arial.ttf        # Font resource
├── .gitignore
└── README.md
```

The implementation is intentionally compact so that the underlying rendering and gameplay logic remains directly accessible instead of being hidden behind a large engine framework.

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

---

## 📌 Project Scope

Eclipse was intentionally designed as a **raycasting engine and playable prototype**.

The goal was not to build a complete commercial FPS, but to implement the core systems required to create a functional pseudo-3D first-person environment.

### Completed Milestone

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

This milestone represents the intended completion point of the project.

---

## 📚 What Eclipse Demonstrates

Eclipse provides hands-on experience with:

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

The project was built to understand the fundamentals of rendering and game-engine development at a lower level rather than relying on a pre-existing 3D engine.

---

## 🚀 Project Status

### **Completed — v1.0**

Eclipse has reached its intended scope as a standalone raycasting engine and playable pseudo-3D FPS prototype.

The project is considered complete at this milestone. Future experimentation may extend the engine, but additional features are not required to consider the current implementation finished.

---

## 👤 Author

**Tanmay Pratap Singh**

Built as a C++ graphics and engine-development project.

---

## 📜 License

This project is open-source and free to use.
