#include <iostream>
using namespace std;

// Initialize the board with numbers 1 through 9
char board[3][3] = { {'1', '2', '3'},
                     {'4', '5', '6'},
                     {'7', '8', '9'} };

char current_marker;
int current_player;

// Function to draw the current state of the board
void drawBoard() {
    // clear screen (Linux/macOS) – you can comment out if not desired
    // system("clear");
    cout << "\n";
    cout << " === TIC TAC TOE ===\n\n";
    cout << "Player 1 (X)  -  Player 2 (O)\n\n";
    
    cout << "     |     |     \n";
    cout << "  " << board[0][0] << "  |  " << board[0][1] << "  |  " << board[0][2] << "  \n";
    cout << "_____|_____|_____\n";
    cout << "     |     |     \n";
    cout << "  " << board[1][0] << "  |  " << board[1][1] << "  |  " << board[1][2] << "  \n";
    cout << "_____|_____|_____\n";
    cout << "     |     |     \n";
    cout << "  " << board[2][0] << "  |  " << board[2][1] << "  |  " << board[2][2] << "  \n";
    cout << "     |     |     \n\n";
}

// Function to place a marker on the board. Returns true if successful, false otherwise.
bool placeMarker(int slot) {
    int row = (slot - 1) / 3;
    int col = (slot - 1) % 3;
    if (board[row][col] != 'X' && board[row][col] != 'O') {
        board[row][col] = current_marker;
        return true;
    }
    return false;
}

// Function to check if there is a winner. Returns the winning player (1 or 2), or 0 if no winner yet.
int checkWin() {
    // Rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return current_player;
    }
    // Columns
    for (int i = 0; i < 3; i++) {
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i])
            return current_player;
    }
    // Diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return current_player;
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return current_player;
    return 0;
}

// Switch player turn and marker
void swapPlayerAndMarker() {
    if (current_marker == 'X') {
        current_marker = 'O';
        current_player = 2;
    } else {
        current_marker = 'X';
        current_player = 1;
    }
}

// Reset the board for a new game session if needed
void resetBoard() {
    char initial = '1';
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = initial++;
        }
    }
}

int main() {
    int winner = 0;
    char playAgain = 'y';

    while (playAgain == 'y' || playAgain == 'Y') {
        resetBoard();
        current_marker = 'X';
        current_player = 1;
        winner = 0;
        int turns = 0;
        while (turns < 9) {
            drawBoard();
            cout << "Player " << current_player << " (" << current_marker << "), enter your slot (1-9): ";
            int slot;
            cin >> slot;
            if (slot < 1 || slot > 9) {
                cout << "Invalid slot! Please choose a number between 1 and 9.\n";
                continue;
            }
            if (!placeMarker(slot)) {
                cout << "Slot occupied! Choose another slot.\n";
                continue;
            }
            winner = checkWin();
            turns++;
            if (winner != 0) {
                drawBoard();
                cout << "Congratulations! Player " << winner << " wins!\n";
                break;
            }
            swapPlayerAndMarker();
        }
        if (winner == 0) {
            drawBoard();
            cout << "It's a tie!\n";
        }
        cout << "\nWould you like to play again? (y/n): ";
        cin >> playAgain;
    }
    cout << "Thanks for playing!\n";
    return 0;
}
