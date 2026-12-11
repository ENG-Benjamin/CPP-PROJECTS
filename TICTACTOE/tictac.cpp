#include <iostream>
#include <algorithm>
#include <limits>

// Include OS-specific headers for instant key presses
#ifdef _WIN32
  #include <conio.h>
#else
  #include <termios.h>
  #include <unistd.h>
#endif

using namespace std;

// ANSI terminal colors: text (FG) and highlight background (BG)
const string RST="\033[0m", DIM="\033[2m", BOLD="\033[1m";
const string FG[] = {"\033[1;36m", "\033[1;31m", "\033[1;32m", "\033[1;33m", "\033[1;35m", "\033[1;34m"};
const string BG[] = {"\033[46;30m", "\033[41;97m", "\033[42;30m", "\033[43;30m", "\033[45;97m", "\033[44;97m"};
const string CNAME[] = {"Cyan", "Red", "Green", "Yellow", "Magenta", "Blue"};

enum Key { K_NONE, K_UP, K_DOWN, K_LEFT, K_RIGHT, K_SELECT, K_QUIT }; // Input actions

// Reads arrow keys, Enter/Space, and Q immediately without pressing Enter
Key getInstantKey() {
#ifdef _WIN32
    int ch = _getch();
    if (ch == 0 || ch == 224) { // Windows arrow key prefix
        switch (_getch()) {
            case 72: return K_UP;
            case 80: return K_DOWN;
            case 75: return K_LEFT;
            case 77: return K_RIGHT;
        }
    }
    if (ch == 13 || ch == 32) return K_SELECT; // Enter or Space
    if (ch == 'q' || ch == 'Q') return K_QUIT;
    return K_NONE;
#else
    // Switch Linux/macOS terminal to raw mode (no line buffering or echo)
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    newt.c_cc[VMIN] = 1;
    newt.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    unsigned char ch = 0;
    Key res = K_NONE;
    if (read(STDIN_FILENO, &ch, 1) == 1) {
        if (ch == 27) { // ESC byte starts an arrow sequence
            unsigned char seq[2];
            if (read(STDIN_FILENO, &seq[0], 1) == 1 && read(STDIN_FILENO, &seq[1], 1) == 1) {
                if (seq[0] == '[' || seq[0] == 'O') {
                    switch (seq[1]) {
                        case 'A': res = K_UP; break;
                        case 'B': res = K_DOWN; break;
                        case 'C': res = K_RIGHT; break;
                        case 'D': res = K_LEFT; break;
                    }
                }
            }
        } else if (ch == '\n' || ch == '\r' || ch == ' ') {
            res = K_SELECT;
        } else if (ch == 'q' || ch == 'Q') {
            res = K_QUIT;
        }
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt); // Restore normal terminal settings
    return res;
#endif
}

class Game {
    char b[3][3]; // 3x3 board (' ', 'X', or 'O')
    char turn = 'X'; // Current player
    int curR = 1, curC = 1; // Cursor position (starts in center)
    int colX, colO; // Chosen color index for each player
    int scoreX = 0, scoreO = 0; // Match win counters
    pair<int,int> winCells[3]; // Coordinates of the 3 winning boxes
    bool hasWinner = false;

    void cls() { cout << "\033[2J\033[1;1H"; } // Clear terminal screen

    // Resets the board and winning highlight for a new round
    void resetBoard() {
        for(int r=0; r<3; r++) for(int c=0; c<3; c++) b[r][c] = ' ';
        curR = 1; curC = 1; turn = 'X'; hasWinner = false;
    }

    // Checks for 3 in a row and saves the winning box coordinates
    bool win(char p) {
        for(int i=0; i<3; i++) {
            if(b[i][0]==p && b[i][1]==p && b[i][2]==p) {
                winCells[0]={i,0}; winCells[1]={i,1}; winCells[2]={i,2};
                return hasWinner = true;
            }
            if(b[0][i]==p && b[1][i]==p && b[2][i]==p) {
                winCells[0]={0,i}; winCells[1]={1,i}; winCells[2]={2,i};
                return hasWinner = true;
            }
        }
        if(b[0][0]==p && b[1][1]==p && b[2][2]==p) {
            winCells[0]={0,0}; winCells[1]={1,1}; winCells[2]={2,2};
            return hasWinner = true;
        }
        if(b[0][2]==p && b[1][1]==p && b[2][0]==p) {
            winCells[0]={0,2}; winCells[1]={1,1}; winCells[2]={2,0};
            return hasWinner = true;
        }
        return false;
    }

    // Returns true if (r, c) is one of the 3 winning boxes
    bool isWinCell(int r, int c) {
        if(!hasWinner) return false;
        for(int i=0; i<3; i++) if(winCells[i].first == r && winCells[i].second == c) return true;
        return false;
    }

    // Checks if all 9 boxes are filled
    bool full() {
        for(int r=0; r<3; r++) for(int c=0; c<3; c++) if(b[r][c]==' ') return false;
        return true;
    }

    // Renders the scoreboard, 3x3 board, hover/winner highlights, and post-game buttons
    void draw(string msg = "", bool gameOver = false, int menuBtn = 0) {
        cls();
        int activeCol = (turn == 'X') ? colX : colO;
        cout << BOLD << "=== 2-PLAYER TIC-TAC-TOE ===\n" << RST
             << FG[colX] << "Player X: " << scoreX << RST << "  |  "
             << FG[colO] << "Player O: " << scoreO << RST << "\n";

        for(int r=0; r<3; r++) {
            cout << (r==0 ? "\n ┌─────┬─────┬─────┐\n │" : " ├─────┼─────┼─────┤\n │");
            for(int c=0; c<3; c++) {
                bool sel = (!gameOver && r==curR && c==curC); // Active cursor box
                bool winBox = isWinCell(r, c); // Part of the winning 3-in-a-row line
                char o = b[r][c];
                string cellStr = (o == ' ') ? " · " : string(" ") + o + " ";
                string col = (o == ' ') ? DIM : FG[o=='X' ? colX : colO];

                // Highlight either the hovered box or the 3 winning boxes
                if(sel || winBox) cout << BG[activeCol] << BOLD << "[" << cellStr << "]" << RST << "│";
                else              cout << col << " " << cellStr << " " << RST << "│";
            }
            cout << "\n";
        }
        cout << " └─────┴─────┴─────┘\n";

        if(!gameOver) {
            cout << DIM << " Arrows: Move | Enter/Space: Place | Q: Quit\n\n" << RST
                 << FG[activeCol] << "Player " << turn << " (" << CNAME[activeCol] << ") Turn" << RST << "\n";
            if(!msg.empty()) cout << msg << "\n";
        } else {
            // Draw Replay / Quit buttons at end of round
            cout << "\n " << msg << "\n\n ";
            if(menuBtn == 0) cout << BG[2] << BOLD << " [ REPLAY ] " << RST << "   " << DIM << "[ QUIT ]" << RST << "\n";
            else             cout << DIM << " [ REPLAY ] " << RST << "   " << BG[1] << BOLD << "[ QUIT ]" << RST << "\n";
            cout << DIM << "\n Arrows: Switch Button | Enter/Space: Confirm\n" << RST;
        }
        cout << flush;
    }

    // Handles arrow navigation between Replay (0) and Quit (1) buttons
    bool endMenu(string resultMsg) {
        int btn = 0;
        while(true) {
            draw(resultMsg, true, btn);
            Key k = getInstantKey();
            if(k == K_LEFT || k == K_RIGHT || k == K_UP || k == K_DOWN) btn = 1 - btn;
            else if(k == K_SELECT) return (btn == 0);
            else if(k == K_QUIT) return false;
        }
    }

public:
    Game(int cX, int cO) : colX(cX), colO(cO) {}

    // Main match and round loop
    void run() {
        while(true) {
            resetBoard();
            string status = "";
            bool replay = false;

            while(true) {
                draw(status);
                status = "";

                // Move cursor or select box
                Key k = getInstantKey();
                if(k == K_QUIT) return;
                if(k == K_UP)    { curR = (curR + 2) % 3; continue; }
                if(k == K_DOWN)  { curR = (curR + 1) % 3; continue; }
                if(k == K_LEFT)  { curC = (curC + 2) % 3; continue; }
                if(k == K_RIGHT) { curC = (curC + 1) % 3; continue; }
                if(k != K_SELECT) continue;

                if(b[curR][curC] != ' ') { status = FG[1] + "Box already occupied!" + RST; continue; }

                b[curR][curC] = turn; // Place piece

                // Check win or draw conditions
                int activeCol = (turn == 'X') ? colX : colO;
                if(win(turn)) {
                    if(turn == 'X') scoreX++; else scoreO++;
                    replay = endMenu(FG[activeCol] + BOLD + "🏆 PLAYER " + string(1, turn) + " WINS! 🏆" + RST);
                    break;
                }
                if(full()) {
                    replay = endMenu(FG[3] + BOLD + "🤝 IT'S A DRAW! 🤝" + RST);
                    break;
                }
                turn = (turn=='X') ? 'O' : 'X'; // Switch turn
            }
            if(!replay) break;
        }
    }
};

// Lets each player pick a unique color before the game starts
int pickColor(string label, int taken = -1) {
    int choice = 1;
    cout << "\nChoose color for " << label << ":\n";
    for(int i=0; i<6; i++) {
        if(i == taken) continue;
        cout << "  " << (i+1) << ". " << FG[i] << CNAME[i] << RST << "\n";
    }
    cout << "> ";
    if(!(cin >> choice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        choice = 1;
    }
    choice = max(1, min(6, choice)) - 1;
    if(choice == taken) choice = (taken + 1) % 6;
    return choice;
}

int main() {
    cout << BOLD << "=== 2-PLAYER TIC-TAC-TOE ===\n" << RST;
    int cX = pickColor("Player X");
    int cO = pickColor("Player O", cX);
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    Game g(cX, cO);
    g.run();
    return 0;
}
