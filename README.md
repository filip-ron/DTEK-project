# Geometry Dash - DTEK-V

A Geometry Dash inspired 2D platform game developed in C for the DTEK-V RISC-V platform as a part of the IS1500 Computer Engineering course at KTH Royal Institute of Technology.

The player automatically moves through a scrolling level and must jump in order to avoid obstacles and onto platforms to reach the finish without colliding with any obstacles.

## Features

- Six playable levels in varying length with different obstacle layouts and themes.
- Automatic horizontal movement, jumping and gravity.
- Collision detection for blocks and spikes.
- Screens for main menu, level selection, pause, restart, game-over and victory.
- Level progress bar, fading attempt counter and finish marker.
- Parallax background and scrolling ground tiles.
- Animated player rotation when jumping/falling.
- Double-buffered VGA rendering.
- Interrupt-driven game timing.


## Controls

| Input | Action |
| --- | --- |
| BTN1 | Jump (hold to jump repeatedly) |
| SW0-SW2 | Select level |
| SW6 | Start selected level |
| SW7 | Return to main menu |
| SW8 | Restart current level |
| SW9 | Pause or resume |

Switches SW6-SW9 triggers when their position changes in either direction.

The level selection is only available in the main menu. The current level is preserved when restarting a level.

### Level selection

Levels are selected using the binary value represented by switches SW0, SW1 and SW2, where SW0 is the least significant bit.

| SW2 | SW1 | SW0 | Level | Color theme |
| --- | --- | --- | --- | --- | 
| 0 | 0 | 0 | 1 | Blue |
| 0 | 0 | 1 | 2 | Green |
| 0 | 1 | 0 | 3 | Yellow |
| 0 | 1 | 1 | 4 | Orange |
| 1 | 0 | 0 | 5 | Red |
| 1 | 0 | 1 | 6 | Purple |
| 1 | 1 | 0 | Unavailable | - |
| 1 | 1 | 1 | Unavailable | - |

## Requirements

- DTEK-V board.
- VGA-compatible display or VGA-to-HDMI converter.
- RISC-V cross-compilation toolchain (`riscv32-unknown-elf-`).
- DTEK-V development tools (`dtekv-run`).
- GNU Make.

## Build and run

Clone the repository:

``` bash
git clone https://github.com/filip-ron/DTEK-project.git
cd DTEK-project
```

Ensure that the RISC-V toolchain and DTEK-V tools are available in your PATH.

Compile the project:

```bash
make clean
make
```

Manually reset the board using BTN0

Check the connection of the boards USB:

```bash
jtagconfig
```

With the DTEK-V board connected, run:

```bash
dtekv-run main.bin
```

A clean build is recommended after modifying header files or level definitions.

## Repository structure

```text
DTEK-project/
├── include/           # Header files and configuration
├── levels/            # Level definitions
├── src/               # Source code
├── tests/             # Desktop tests
├── boot.S             # Startup code
├── dtekv-script.lds   # Linker script
├── softfloat.a        # Supporting library
├── Makefile          # Build and test configuration
└── README.md
```

## Software architecture

The project is divided into separate modules to separate game logic, rendering and hardware interaction.

| Module | Responsibility |
| --- | --- |
| `main.c` | Initialisation, main loop and frame presentation |
| `game.c` | Game logic and state management |
| `player.c` | Player movement, jumping and gravity |
| `collision.c` | Collision detection and resolution |
| `graphics.c` | Graphics rendering and user interface |
| `input.c` | Button and switch input |
| `level.c` | Level loading and progress calculation |
| `timer.c` | Hardware timer and interrupt handling |

Shared configuration values, such as screen dimensions, movement speed, gravity and obstacle limits are all defined in `include/config`.

### Architecture diagram

```mermaid
flowchart TD
    T[Timer interrupt] --> M[Main loop]
    M --> I[Input]
    I --> G[Game controller]
    M --> G
    G --> P[Player physics]
    G --> C[Collision detection]
    G --> L[Level management]
    L --> D[Level definitions]
    G --> S[Game state]
    S --> R[Graphics renderer]
    M --> R
    R --> V[VGA framebuffers]
```

## Game mechanics

The game uses a target update frequency of 60 Hz, controlled by hardware timer interrupts.

The player moves at a constant speed horizontally at a speed of four pixels per update. The vertical movement is controlled by velocity and gravity, with jumping permitted only when the player is grounded.

The camera follows the player horizontally, while obstacles are stored using world coordinates.

Blocks can be landed on from above, while other block collisions are lethal. The spike collisions are calculated using the triangular shape of the obstacle.

The game operates in five different states:

- Menu
- Running
- Paused
- Game over
- Won

The gameplay updates are only performed while the game is running.

## Graphics

The graphics implementation uses the DTEK-V VGA controller with a resolution of 320 x 240 pixels and 8-bit RGB332 color encoding.

The double buffering separates the displayed framebuffer from the framebuffer currently being drawn to, reducing visible rendering artefacts.

The graphic module implements:

- Pixel, rectangle and triangle drawing primitives
- Screen clipping and off-screen obstacle culling.
- Bitmap font rendering.
- Camera-relative obstacle rendering.
- Parallax background and scrolling ground tiles.
- Individual color themes for each level.
- Player rotation using fixed-point arithmetic and a precomputed trigonometry lookup table.
- Progress bar, fading attempt counter and finish marker.
- Main menu and game state overlays.

The player's rotation is purely visual and does not affect it's collision hitbox.

The static screens are only redrawn when relevant game state or selection changes, avoiding unecessary rendering.

## Level design

The six levels are defined in separate header files in the `levels/` directory.

Each level contains:

- Player starting position.
- Finish position.
- Array of spikes.
- Array of blocks.

The obstacles are defined using world coordinates and dimensions. Additionally spikes specify whether they are upright or upside down.

Levels are registered and loaded through `src/level.c`.

The levels feature different obstacle combinations, lengths, difficulty and color schemes.

## Authors

- Filip Rönström
- Edward Åsbrink




