#ifndef INPUT_H
#define INPUT_H

enum Key {
    K_NONE,
    K_UP,
    K_DOWN,
    K_LEFT,
    K_RIGHT,
    K_SELECT,    // Enter
    K_SPACE,     // Space
    K_BACKSPACE, // Backspace / Delete
    K_CHAR,      // Printable character (stored in outChar)
    K_QUIT       // Esc (or Q in menu mode)
};

// Reads a single keypress immediately; sets outChar when returning K_CHAR
Key getInput(char& outChar);

// Convenience wrapper for menus/buttons (treats 'q'/'Q' as K_QUIT)
Key getInstantKey();

#endif // INPUT_H
