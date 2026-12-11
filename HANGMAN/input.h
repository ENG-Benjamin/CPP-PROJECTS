#ifndef INPUT_H
#define INPUT_H

enum Action {
    A_NONE,
    A_LETTER,
    A_HINT,
    A_SELECT,
    A_QUIT,
    A_LEFT,
    A_RIGHT,
    A_UP,
    A_DOWN,
    A_NUM
};

struct InputEvent {
    Action act = A_NONE;
    char ch = 0;
};

// Reads a single keypress immediately without waiting for Enter
InputEvent getInstantInput();

#endif // INPUT_H
