GEOMETRY DASH - DTEK-V
=====================

A Geometry Dash inspired 2D platform game developed in C for the
DTEK-V RISC-V platform as part of the IS1500 Computer Engineering
course at KTH Royal Institute of Technology.

Authors:
- Filip Rönström
- Edward Åsbrink


1. REQUIREMENTS
---------------

- DTEK-V board.
- VGA-compatible display or HDMI display with a VGA-to-HDMI converter.
- RISC-V cross-compilation toolchain (riscv32-unknown-elf-).
- DTEK-V development tools (dtekv-run).
- GNU Make.


2. COMPILATION
--------------

Extract the ZIP file and navigate to the project directory containing
the Makefile.

Ensure that the RISC-V toolchain and DTEK-V development tools are
available in your PATH.

Compile the project using the following commands:

    make clean
    make

This generates the executable binary main.bin.

A clean build is recommended after modifying header files or level
definitions.


3. RUNNING THE GAME
-------------------

Connect the DTEK-V board to the computer using USB and connect the
display to the board.

Manually reset the board using BTN0.

Verify the USB connection using:

    jtagconfig

Upload and run the game using:

    dtekv-run main.bin

The main menu should now appear on the connected display.


4. CONTROLS
-----------

BTN1      Jump (hold to jump repeatedly)
SW0-SW2   Select level
SW6       Start selected level
SW7       Return to main menu
SW8       Restart current level
SW9       Pause or resume

Switches SW6-SW9 trigger when their position changes in either
direction.

Level selection is only available in the main menu. The current
level is preserved when restarting.


5. LEVEL SELECTION
------------------

Levels are selected using the binary value represented by switches
SW0, SW1 and SW2, where SW0 is the least significant bit.

SW2   SW1   SW0   Level         Color theme
-------------------------------------------
 0     0     0      1           Blue
 0     0     1      2           Green
 0     1     0      3           Yellow
 0     1     1      4           Orange
 1     0     0      5           Red
 1     0     1      6           Purple
 1     1     0      Unavailable
 1     1     1      Unavailable

Select a level and flick SW6 to start.


6. GAMEPLAY
-----------

The player automatically moves horizontally through the level.
Use BTN1 to jump over spikes and onto platforms.

The objective is to reach the finish without colliding with any
obstacles.

If the player dies, flick SW8 to restart the current level or SW7
to return to the main menu.