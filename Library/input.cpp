#include "input.h"

#ifdef _WIN32
  #include <conio.h>
#else
  #include <sys/select.h>
  #include <termios.h>
  #include <unistd.h>
#endif

Key getInput(char& outChar) {
    outChar = 0;
#ifdef _WIN32
    int ch = _getch();
    if (ch == 27) return K_QUIT;
    if (ch == 0 || ch == 224) {
        switch (_getch()) {
            case 72: return K_UP;
            case 80: return K_DOWN;
            case 75: return K_LEFT;
            case 77: return K_RIGHT;
        }
        return K_NONE;
    }
    if (ch == 13) return K_SELECT;
    if (ch == 8)  return K_BACKSPACE;
    if (ch == 32) { outChar = ' '; return K_SPACE; }
    if (ch >= 33 && ch <= 126) { outChar = (char)ch; return K_CHAR; }
    return K_NONE;
#else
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
        if (ch == 27) {
            // Wait briefly (20ms) to distinguish standalone Esc from arrow escape sequence
            fd_set fds;
            FD_ZERO(&fds);
            FD_SET(STDIN_FILENO, &fds);
            struct timeval tv = {0, 20000};
            if (select(STDIN_FILENO + 1, &fds, nullptr, nullptr, &tv) > 0) {
                unsigned char seq[2];
                if (read(STDIN_FILENO, &seq[0], 1) == 1 && read(STDIN_FILENO, &seq[1], 1) == 1) {
                    if (seq[0] == '[' || seq[0] == 'O') {
                        if (seq[1] == 'A') res = K_UP;
                        else if (seq[1] == 'B') res = K_DOWN;
                        else if (seq[1] == 'C') res = K_RIGHT;
                        else if (seq[1] == 'D') res = K_LEFT;
                    }
                }
            } else {
                res = K_QUIT;
            }
        } else if (ch == '\n' || ch == '\r') {
            res = K_SELECT;
        } else if (ch == 127 || ch == 8) {
            res = K_BACKSPACE;
        } else if (ch == ' ') {
            outChar = ' ';
            res = K_SPACE;
        } else if (ch >= 33 && ch <= 126) {
            outChar = (char)ch;
            res = K_CHAR;
        }
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return res;
#endif
}

Key getInstantKey() {
    char ch = 0;
    Key k = getInput(ch);
    if (k == K_CHAR && (ch == 'q' || ch == 'Q')) return K_QUIT;
    return k;
}
