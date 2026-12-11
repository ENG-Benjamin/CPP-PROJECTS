TERMINAL HANGMAN
================

FILES
-----
- main.cpp      : Program entry point
- hangman.h/cpp : Game state, word bank, menus, gallows rendering, animations, and loop
- input.h/cpp   : Cross-platform instant keyboard input (Linux/macOS/Windows)
- colors.h      : ANSI terminal color definitions and screen/sleep helpers
- Makefile      : Build automation rules

HOW TO BUILD AND RUN
--------------------
1. Open a terminal in the HANGMAN directory:
   cd HANGMAN

2. Build the executable:
   Option A (using make):
     make

   Option B (using g++ directly):
     g++ -std=c++17 -Wall -Wextra -O2 main.cpp hangman.cpp input.cpp -o hangman

3. Run the game:
   ./hangman        (Linux / macOS)
   hangman.exe      (Windows)

4. Clean build files (optional):
   make clean

CONTROLS
--------
- Main Menu  : Start, Difficulty Level (Easy/Normal/Hard), Help, Quit
- Menus      : Arrow keys to switch, Enter/Space to confirm, Esc to quit
- Gameplay   : Type A-Z to guess a letter, Tab for a hint (-1 life), Esc to quit
