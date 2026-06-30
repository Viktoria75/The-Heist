<div align="center">
  <h1>The Heist 3D</h1>
  <p>
    <img src="https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white" alt="C++" />
    <img src="https://img.shields.io/badge/Raylib-FFFFFF?style=for-the-badge&logoColor=black" alt="Raylib" />
  </p>
  <p><strong>A tense, top-down 3D stealth and inventory-management puzzle game.</strong></p>
</div>

## The Game

*You are a thief. Not by choice, but by necessity. Your family is starving, and the landlord wants his dues. Tonight, you break into the merchant's vault. Sneak past the guards, grab what you can, and manage your limited bag space. Get out alive.*

**The Heist 3D** is a thrilling stealth game built from scratch in C++ and Raylib. It combines tactical stealth maneuvering with a "Tetris-like" grid inventory puzzle. You must infiltrate heavily guarded vaults, loot treasure chests, maximize your limited bag space by carefully rotating and placing items, and escape before you are caught.

---

## Features & Technical Implementation

This project is built using modern C++ and the [Raylib](https://www.raylib.com/) library, focusing on clean architecture, state management, and custom implementations of standard game mechanics.

### Core Game State Machine
The game flow is controlled by a robust State Machine architecture (`Game.cpp`), seamlessly transitioning players between different states:
*   `MENU` & `INTRO` (Story exposition)
*   `TUTORIAL` (Learning mechanics)
*   `STEALTH` (The main 3D gameplay loop)
*   `INVENTORY` (The 2D loot management puzzle)
*   `LEVEL_CLEAR`, `WIN`, and `GAME_OVER`

### 3D Levels & Tile-Based Logic
The world exists in a 3D space but is driven by a 2D grid-based matrix map under the hood (`Level.cpp`). 
*   **Procedural-like 3D Rendering:** The 2D matrix (`levelMap`) is parsed dynamically to render 3D primitives (Cubes, Planes) creating the environment geometry.
*   **Collision Detection:** The player and enemies use bounding-box and point-based collision detection against the 2D grid logic to ensure buttery smooth movement against walls.

### Stealth Mechanics & Cover System
The cover system relies on line-of-sight (LoS) raycasting.
*   **Tall Cover / Walls:** Blocks movement and completely breaks enemy line of sight.
*   **Short Cover:** Blocks enemy vision *only* if the player is currently crouching.
*   **Player Controller:** The player (`Player.cpp`) has variable speed mechanics (walking vs. crouching). Crouching reduces speed but utilizes the short cover mechanics to evade detection.

### Enemy AI & Vision Cones
To ensure the stealth puzzle feels completely fair and predictable, the enemies use a highly deterministic **Waypoint Patrol System** combined with mathematical vision logic (`Enemy.cpp`) rather than complex, unpredictable behavior trees.
*   **Patrol Routes:** Enemies interpolate seamlessly between predefined vector waypoints.
*   **Vision Cones:** Enemy vision is calculated using the vector dot product to check if the player is within their Field of View (FOV) angle, combined with a distance magnitude check.
*   **Raycast LoS:** If the player is inside the cone radius, a ray is cast from the enemy to the player. The ray steps through the 2D matrix map; if it hits a wall or tall cover (or short cover if the player is crouching), the player remains hidden. 
*   **Visualized Vision Cones:** The vision cones are actually rendered dynamically in 3D using triangle fans and custom raycasting. The rendered cone actively wraps around corners and clips against walls to show you *exactly* what the enemy can see.

### Grid-Based Inventory Puzzle (Tarkov/Resident Evil Style)
When a chest is opened, the game switches from 3D stealth to a 2D UI overlay (`Item.cpp`). 
*   **The Matrix Grid:** The player's bag is a 2D integer array matrix. 
*   **Spatial Tetris:** Items are defined as 2D shape matrices (e.g., a 1x4 sword, a 3x2 crown). 
*   **Rotation Logic:** Matrix transposition and row-reversal algorithms allow items to be rotated 90 degrees to fit tightly into the bag.
*   **Validation:** Collision algorithms check the item's shape matrix against the bag's grid matrix to ensure pieces don't overlap and stay within bounds before allowing placement.

---

## How to Build and Run

### Prerequisites
*   A C++ compiler (GCC, Clang, or MSVC)
*   [CMake](https://cmake.org/) (Version 3.10+)
*   [Raylib](https://github.com/raysan5/raylib) installed on your system.

### Build Instructions
```bash
mkdir build
cd build
cmake ..
make
./raylibGame
```

---

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
