#include <iostream>
#include "interface.h"
#include "game.h"
#include<interface.h>
bool play(char board[3][3], char player, int &moves) {
    int choice;

    while (true) {
        cout << "Player " << player << ", choose an empty window (1-9): ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Please enter a number from 1 to 9.\n";
            continue;
        }

        if (choice < 1 || choice > 9) {
            cout << "Please enter a number from 1 to 9.\n";
            continue;
        }

        int row = (choice - 1) / 3;
        int col = (choice - 1) % 3;

        if (board[row][col] == 'X' || board[row][col] == 'O') {
            cout << "That window is already taken! Choose an empty one.\n";
            continue;
        }

        board[row][col] = player;
        moves++;
        break;
    }

    displayBoard(board);

    // Win check first: the 9th move can still be a winning move
    if (moves >= 5 && checkWinner(board)) {
        cout << "Player " << player << " wins!\n";
        return true;   // game over
    }

    if (moves == 9) {
        cout << "It's a draw!\n";
        return true;   // game over
    }

    return false;      // game continues
}
