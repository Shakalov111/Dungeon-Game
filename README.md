# Project Documentation: «Dungeon Game»

## 1. General Overview
**Dungeon Game** is a 2D dungeon-crawler game featuring procedural level generation. The project is written in **C++** using the **Raylib** graphics library.

**Key Features:**
* **Procedural Map Generation:** Every time the game starts, a new dungeon with rooms and wide corridors is generated.
* **Smooth Camera:** The camera follows the player and renders only the portion of the map currently visible on screen.
* **Real-Time Combat:** The player can perform melee attacks aimed toward the mouse cursor.
* **Enemies:** Opponents detect the player within a certain radius, chase them, and navigate around walls.
* **Minimap:** The top-right corner displays a scaled overview of the entire level showing the player and active enemies.

---

## 2. Program Structure

The program is organized using classes and structures, each responsible for a specific part of the game:

* **`TileType` and `TILE_SIZE`** — define the size of a single tile (32 pixels) and the types of tiles on the map (wall, floor, door, chest).
* **`struct Room`** — describes an individual room: its map coordinates, width, height, overlap checks against other rooms, and center-point calculation.
* **`class Dungeon`** — the main level class. Stores the 2D grid of map tiles (`map`), generates rooms and corridors, handles wall collisions, renders the visible area, and draws the minimap.
* **`class Enemy`** — describes an enemy. Stores its position, health (3 HP), randomized movement speed, and detection radius. When the player gets close enough, the enemy moves toward them.
* **`class Player`** — describes the player. Handles movement, wall collisions, aiming toward the mouse cursor, and sword attacks.

---

## 3. How Core Mechanics Work

### Dungeon Generation
First, the entire map (100 by 100 tiles) is filled with walls. Next, the program makes 35 attempts to place rooms of random sizes. If a new room is not too close to existing ones, it is carved into the map array as floor tiles and connected to the previous room via an L-shaped corridor. A special "brush" helper (`carveCorridorBrush`) is used to carve out corridors several tiles wide. Finally, a few extra corridors are added between random rooms so the level layout is non-linear.

### Movement and Wall Collisions
To prevent the character from moving faster diagonally than horizontally or vertically, the movement direction vector is normalized before updating coordinates. Wall collision checks (`CheckWallCollision`) are performed separately for horizontal and vertical movement—this prevents the player and enemies from getting stuck on walls, allowing them to slide smoothly along edges.

### Player Combat
Because the camera zooms in and moves with the player, the program converts the mouse cursor's screen coordinates into game-world coordinates (`GetScreenToWorld2D`). When the left mouse button is clicked, a hit zone briefly appears in front of the player toward the cursor. Any enemy overlapping this rectangle takes 1 point of damage.

### Minimap and UI
The minimap is drawn on top of the scene after exiting camera mode (`EndMode2D`), keeping it fixed in the top-right corner of the screen. Each walkable floor tile is scaled down to a 2x2 pixel square. The player is marked with a gold dot, and living enemies are marked with red dots.

---

## 4. Game Loop and Controls

In the `main()` function, the game window is initialized at 60 FPS, the level is generated, the player is placed in the center of the first room, and one enemy is spawned in the center of every other room.

During each frame of the main game loop, the following steps occur:
1. Player movement and attack logic are updated.
2. Movement for all living enemies is updated.
3. The camera target is updated to follow the player.
4. The dungeon, enemies, and player are rendered on screen.
5. The minimap and control hints are drawn on top.

**Controls:**
* **W, A, S, D** or **Arrow Keys** — Move the character.
* **Mouse Cursor** — Aim look and attack direction.
* **Left Mouse Button (LMB)** — Melee attack.
* **ESC** — Exit the game.
