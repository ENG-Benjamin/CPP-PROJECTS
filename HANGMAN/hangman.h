#ifndef HANGMAN_H
#define HANGMAN_H

#include <string>
#include <utility>
#include <vector>

class Hangman {
    int maxWrong = 6;                     // Set per-round from difficulty
    std::string secret, category;
    std::string difficulty = "Normal";    // Easy / Normal / Hard
    std::vector<bool> guessed;
    int wrong = 0, wins = 0, losses = 0;
    bool hintUsed = false;

    std::vector<std::pair<std::string, std::vector<std::string>>> wordBank = {
        {"Animals",   {"ELEPHANT", "GIRAFFE", "DOLPHIN", "PENGUIN", "TIGER"}},
        {"Fruits",    {"BANANA", "ORANGE", "MANGO", "CHERRY", "GRAPE"}},
        {"Countries", {"BRAZIL", "CANADA", "JAPAN", "EGYPT", "KENYA"}},
    };

    void resetRound(const std::string& cat);
    bool isWordSolved() const;
    std::string faceFor(int w, bool happy) const;

    void drawGallows(int sway = 0, int flashStage = 0, bool happy = false);
    void draw(const std::string& msg = "", bool gameOver = false, int menuBtn = 0,
              int sway = 0, int flashStage = 0, char popLetter = 0, bool happy = false);

    void playIntro();
    void animateCorrectLetter(char letter);
    void animateWrongGuess();
    void animateVictory();
    void animateDefeat();

    void useHint(std::string& status);
    std::string selectFromMenu(const std::string& prompt,
                               const std::vector<std::string>& items,
                               int defaultIdx = 0);
    int showMainMenu();
    void showHelp();
    void chooseDifficulty();
    std::string chooseCategory();
    bool endMenu(const std::string& resultMsg, bool happy = false);

public:
    Hangman();
    void run();
};

#endif // HANGMAN_H
