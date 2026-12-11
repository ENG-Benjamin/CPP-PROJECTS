#include "input.h"

#ifdef _WIN32
#include <conio.h>

InputEvent getInstantInput() {
    InputEvent ev;
    int c = _getch();
    if (c == 27) { ev.act = A_QUIT;   return ev; }
    if (c == 9)  { ev.act = A_HINT;   return ev; }
    if (c == 13 || c == 32) { ev.act = A_SELECT; return ev; }
    if (c == 224 || c == 0) {
        int c2 = _getch();
        switch (c2) {
            case 72: ev.act = A_UP;    break;
            case 80: ev.act = A_DOWN;  break;
            case 75: ev.act = A_LEFT;  break;
            case 77: ev.act = A_RIGHT; break;
            default: ev.act = A_NONE;  break;
        }
        return ev;
    }
    if (c >= '1' && c <= '9') { ev.act = A_NUM; ev.ch = (char)c; return ev; }
    if (c >= 'a' && c <= 'z') c -= 32;
    if (c >= 'A' && c <= 'Z') { ev.act = A_LETTER; ev.ch = (char)c; }
    return ev;
}
#else
#include <cstdio>
#include <termios.h>
#include <unistd.h>

InputEvent getInstantInput() {
    InputEvent ev;
    termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if (c == EOF) return ev;
    if (c == 27) {
        int c2 = getchar();
        if (c2 == '[') {
            int c3 = getchar();
            switch (c3) {
                case 'A': ev.act = A_UP;    return ev;
                case 'B': ev.act = A_DOWN;  return ev;
                case 'C': ev.act = A_RIGHT; return ev;
                case 'D': ev.act = A_LEFT;  return ev;
                default:  ev.act = A_NONE;  return ev;
            }
        }
        ev.act = A_QUIT;
        return ev;
    }
    if (c == '\t')             { ev.act = A_HINT;   return ev; }
    if (c == '\n' || c == ' ') { ev.act = A_SELECT; return ev; }
    if (c >= '1' && c <= '9')  { ev.act = A_NUM; ev.ch = (char)c; return ev; }
    if (c >= 'a' && c <= 'z')  c -= 32;
    if (c >= 'A' && c <= 'Z')  { ev.act = A_LETTER; ev.ch = (char)c; }
    return ev;
}
#endif
