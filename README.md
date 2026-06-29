# Space Wars — 2 Player Space Battle

> **Coursework project** for the **C++ Programming** course at the
> **Athens University of Economics and Business (AUEB)**, Department of Informatics — **3rd semester**.
> Author: **Christos Lavidas**

---

## Overview

**Space Wars** is a local two-player (versus) space-combat game written in **C++** using the
**SGG (Simple Game Graphics)** library. Two spaceships face off on a split battlefield, firing
laser beams at each other while dodging drifting meteors. The first to drain the opponent's
health bar wins the round, and the game keeps an ongoing score across rounds.

The project demonstrates core object-oriented programming concepts in C++: inheritance,
polymorphism, encapsulation, a game-loop architecture (update/draw cycle), collision detection,
and basic state-machine management for menus and game flow.

## Screenshots

### Main Menu
![Main Menu](screenshots/menu.png)

### Difficulty Selection
![Select Difficulty](screenshots/difficulty.png)

### Gameplay
![Gameplay](screenshots/gameplay.png)

## Features

- **Two-player local multiplayer** on a single keyboard.
- **Full menu system**: main menu, player name entry, difficulty selection, countdown, and an
  end-of-round screen.
- **Three difficulty levels** (Easy / Medium / Hard) that change meteor count and spawn rate.
- **Health bars** for each player and a **persistent score** across rounds.
- **Laser combat** with glowing projectiles and **meteor hazards** that bounce and deal damage.
- **Replay options** after each round: play again, change level, or return to the main menu.

## How to Run

### Option A — Play the pre-built game (Windows)
1. Download / clone the repository.
2. Open the `bin/` folder.
3. Run `SpaceWars.exe`. (The required DLLs and `assets/` are already in `bin/`.)

### Option B — Build from source
1. Open `SpaceWars.sln` in **Visual Studio 2022**.
2. Select the **Debug | x64** configuration.
3. Press **F5** to build and run.

## Game Flow

1. **Main Menu** — press **ENTER** to start.
2. **Name Entry** — type each player's name, then **ENTER**.
3. **Difficulty** — choose Easy / Medium / Hard with **Up/Down**, confirm with **ENTER**.
4. **Countdown** — 3, 2, 1, FIGHT!
5. **Gameplay** — battle with lasers while avoiding meteors.
6. **End Screen** — three options:
   - **NEXT ROUND** — play again (keeps the score)
   - **CHANGE LEVEL** — pick a new difficulty
   - **MAIN MENU** — go back to the start

## Controls

| Player | Move    | Shoot |
|--------|---------|-------|
| P1     | W A S D | R     |
| P2     | Arrows  | L     |

In menus: **Up/Down** to navigate, **ENTER** to confirm, **ESC** to go back.

## Difficulty

| Level  | Max Meteors | Spawn Rate     |
|--------|-------------|----------------|
| Easy   | 2           | every 4 s      |
| Medium | 4           | every 2.5 s    |
| Hard   | 7           | every 1.5 s    |

## Source Code Overview

| File              | Responsibility                                                        |
|-------------------|----------------------------------------------------------------------|
| `main.cpp`        | Entry point (WinMain, no console window)                              |
| `gamestate.h/cpp` | Central manager: menus, names, difficulty, gameplay, end screen, score |
| `gameobject.h/cpp`| Base class for all game objects                                       |
| `level.h/cpp`     | Background plus update/draw of the players                            |
| `player.h/cpp`    | Player 1 — WASD + R, laser, collision                                 |
| `player2.h/cpp`   | Player 2 — Arrows + L, laser, collision                              |
| `Bullet.h/cpp`    | Laser beam — glow, movement, collision                               |
| `Asteroid.h/cpp`  | Meteor — spawn, movement, bounce, damage                            |
| `util.h`          | `SETCOLOR` macro                                                      |
| `utility.h`       | `checkCollision` function                                             |

## Project Structure

```
SpaceWars/
├── SpaceWars.sln          <- Open this in Visual Studio
├── SpaceWars/             <- Source code (.cpp, .h)
├── bin/
│   ├── SpaceWars.exe       <- Pre-built game
│   ├── assets/             <- Images, sounds, font
│   └── *.dll               <- Runtime DLLs
├── include/sgg/           <- SGG library headers
├── lib/                   <- SGG library files
├── screenshots/           <- Images used in this README
└── README.md              <- This file
```

## Technologies

- **Language:** C++
- **Graphics/Audio:** SGG (Simple Game Graphics) library, built on SDL2 / OpenGL
- **Build:** Visual Studio 2022 (MSVC, x64)

---

*Developed as part of the C++ course, AUEB — Department of Informatics, 3rd semester.*
