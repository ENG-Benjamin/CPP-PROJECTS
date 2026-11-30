#ifndef GAME_H
#define GAME_H

// Reset the board to initial numbers 1-9
void resetBoard(char board[3][3]);

// Play a turn; returns true if the game is over after this move
bool play(char board[3][3], char player, int &moves);

// Ask the player if they want to restart
bool askRestart();

// Check if there is a winner
bool checkWinner(char board[3][3]);

// UI functions
void displayBoard(char board[3][3]);
void showIntro();

#endif // GAME_H