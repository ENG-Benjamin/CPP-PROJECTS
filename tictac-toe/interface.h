#ifndef INTERFACE_H
#define INTERFACE_H

#include <iostream>
using namespace std;

// Display the current board state
inline void displayBoard(char board[3][3]) {
    cout << "   ┌───┬───┬───\n";
    for (int i = 0; i < 3; ++i) {
        cout << "  " << " │ " << board[i][0] << " │ " << board[i][1] << " │ " << board[i][2] << " │\n";
        if (i < 2) cout << "   ├───┼───┼───\n";
    }
    cout << "   └───┴───┴───\n\n";
}

// Show the introductory banner
inline void showIntro() {
    cout << R"(
  ╔═══════════════════════════════════════════════════════╗
  ║                                                       ║
  ║   ████████ ██  ██████   ████████  █████   ██████      ║
  ║      ██    ██ ██           ██    ██   ██ ██           ║
  ║      ██    ██ ██           ██    ███████ ██           ║
  ║      ██    ██ ██           ██    ██   ██ ██           ║
  ║      ██    ██  ██████      ██    ██   ██  ██████      ║
  ║                                                       ║
  ║              ████████  ██████  ███████                ║
  ║                 ██    ██    ██ ██                     ║
  ║                 ██    ██    ██ █████                  ║
  ║                 ██    ██    ██ ██                     ║
  ║                 ██     ██████  ███████                ║
  ║                                                       ║
  ╠═══════════════════════════════════════════════════════╣
  ║   Player 1: [X]           vs.           Player 2: [O] ║
  ║   Goal: Get 3 aligned to win!                         ║
  ║   How to play: Enter (1-9).                           ║
  ╚═══════════════════════════════════════════════════════╝
)" << "\n";
}

#endif // INTERFACE_H