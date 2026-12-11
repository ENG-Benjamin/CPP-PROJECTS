#ifndef GAME_H
#define GAME_H

#include <string>
#include <utility>

class Game {
    char b[3][3];                    // 3x3 board (' ', 'X', or 'O')
    char turn = 'X';                 // Current player
    int curR = 1, curC = 1;          // Cursor position (starts in center)
    int colX, colO;                  // Chosen color index for each player
    int scoreX = 0, scoreO = 0;      // Match win counters
    std::pair<int, int> winCells[3]; // Coordinates of the 3 winning boxes
    bool hasWinner = false;

    void cls();
    void resetBoard();
    bool win(char p);
    bool isWinCell(int r, int c) const;
    bool full() const;
    void draw(const std::string& msg = "", bool gameOver = false, int menuBtn = 0);
    bool endMenu(const std::string& resultMsg);

public:
    Game(int cX, int cO);
    void run();
};

#endif // GAME_H
