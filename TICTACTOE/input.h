#ifndef INPUT_H
#define INPUT_H

enum Key {
    K_NONE,
    K_UP,
    K_DOWN,
    K_LEFT,
    K_RIGHT,
    K_SELECT,
    K_QUIT
};

// Reads arrow keys, Enter/Space, and Q immediately without pressing Enter
Key getInstantKey();

#endif // INPUT_H
