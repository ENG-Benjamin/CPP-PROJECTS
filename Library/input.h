#ifndef INPUT_H
#define INPUT_H

enum Key {
    K_NONE,
    K_UP,
    K_DOWN,
    K_SELECT, // Enter
    K_SPACE,  // Space (used to toggle multi-select)
    K_QUIT
};

// Reads arrow keys, Enter, Space, and Q/Esc immediately without pressing Enter
Key getInstantKey();

#endif // INPUT_H
