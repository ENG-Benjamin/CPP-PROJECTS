2-PLAYER TIC-TAC-TOE
====================

FILES
-----
- main.cpp   : Color selection and program entry point
- game.h/cpp : Game state, board rendering, win/draw logic, and match loop
- input.h/cpp: Cross-platform instant keyboard input (Linux/macOS/Windows)
- colors.h   : ANSI terminal color definitions
- Makefile   : Build automation rules

HOW TO BUILD AND RUN
--------------------
1. Open a terminal in the TICTACTOE directory:
   cd TICTACTOE

2. Build the executable:
   Option A (using make):
     make

   Option B (using g++ directly):
     g++ -std=c++17 -Wall -Wextra -O2 main.cpp game.cpp input.cpp -o tictac

3. Run the game:
   ./tictac        (Linux / macOS)
   tictac.exe      (Windows)

4. Clean build files (optional):
   make clean

CONTROLS
--------
- Main Menu  : Start, Tournament (choose rounds + overall winner), Help, Quit
- Arrow keys : Move cursor / switch buttons
- Enter/Space: Place X or O / confirm menu selection
- Q          : Quit the game
