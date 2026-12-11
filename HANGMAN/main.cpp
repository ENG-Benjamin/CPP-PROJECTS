#include "hangman.h"

#include <iostream>

int main() {
    Hangman game;
    game.run();
    std::cout << "\033[2J\033[1;1HThanks for playing Hangman!\n";
    return 0;
}
