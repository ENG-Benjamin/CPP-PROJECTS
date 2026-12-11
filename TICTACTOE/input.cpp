#include "input.h"

#ifdef _WIN32
  #include <conio.h>
#else
  #include <termios.h>
  #include <unistd.h>
#endif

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
