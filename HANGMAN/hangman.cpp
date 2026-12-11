#include "hangman.h"
#include "colors.h"
#include "input.h"

#include <cstdlib>
#include <ctime>
#include <iostream>

using std::cout;
using std::flush;
using std::string;
using std::vector;

Hangman::Hangman() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));
}

void Hangman::resetRound(const string& cat) {
    category = cat;
    hintUsed = false;
    wrong = 0;
    guessed.assign(26, false);

    // Difficulty affects lives and word pool
    if (difficulty == "Easy")      maxWrong = 8;
    else if (difficulty == "Hard") maxWrong = 4;
    else                           maxWrong = 6;

    for (auto& p : wordBank) {
        if (p.first == cat && !p.second.empty()) {
            vector<string> pool;
            for (auto& w : p.second) {
                if (difficulty == "Hard" && w.size() < 6) continue;
                pool.push_back(w);
            }
            if (pool.empty()) pool = p.second;
            secret = pool[std::rand() % pool.size()];
            return;
        }
    }
    secret = "HANGMAN";
}

bool Hangman::isWordSolved() const {
    for (char c : secret)
        if (!guessed[c - 'A']) return false;
    return true;
}

string Hangman::faceFor(int w, bool happy) const {
    if (happy)         return "^_^";
    if (w >= maxWrong) return "x_x";
    double pct = static_cast<double>(w) / maxWrong;
    if (pct < 0.15) return "•_•";
    if (pct < 0.35) return "•‿•";
    if (pct < 0.55) return "⊙_⊙";
    if (pct < 0.75) return "o_o";
    return "O_O";
}

void Hangman::drawGallows(int sway, int flashStage, bool happy) {
    bool dead = (wrong >= maxWrong);

    auto colorFor = [&](int threshold) -> string {
        if (wrong < threshold)       return "";
        if (flashStage == threshold) return YELLOW + BOLD;
        if (dead)                    return RED;
        if (happy)                   return GREEN;
        return CYAN;
    };

    string face = faceFor(wrong, happy);

    cout << "\n";
    cout << "    ┌─────────┐\n";
    cout << "    │         │\n";

    if (wrong >= 1) {
        string c = colorFor(1);
        cout << "    │       " << c << "╭───╮" << RST << "\n";
        cout << "    │       " << c << "│" << face << "│" << RST << "\n";
        cout << "    │       " << c << "╰─┬─╯" << RST << "\n";
    } else {
        cout << "    │\n";
        cout << "    │\n";
        cout << "    │\n";
    }

    if (wrong >= 2) {
        string c = colorFor(2);
        cout << "    │         " << c << "│" << RST << "\n";
    } else {
        cout << "    │\n";
    }

    if (wrong >= 3) {
        string c = colorFor(3);
        cout << "    │        " << c << "╱│╲" << RST << "\n";
    } else {
        cout << "    │\n";
    }

    if (wrong >= 4) {
        string c = colorFor(4);
        string legs = "╱ ╲";
        if (sway < 0)      legs = "╱╲ ";
        else if (sway > 0) legs = " ╱╲";
        cout << "    │        " << c << legs << RST << "\n";
    } else {
        cout << "    │\n";
    }

    cout << "    │\n";
    cout << "  ══╧═════════════\n";
}

void Hangman::draw(const string& msg, bool gameOver, int menuBtn,
                   int sway, int flashStage, char popLetter, bool happy) {
    cls();
    cout << BOLD << "H A N G M A N\n" << RST;

    drawGallows(sway, flashStage, happy);

    cout << "\n" << BOLD << "=== TERMINAL HANGMAN ===" << RST << "\n"
         << GREEN << "Wins: " << wins << RST << "  |  "
         << RED   << "Losses: " << losses << RST << "  |  "
         << YELLOW << "Lives: " << (maxWrong - wrong) << "/" << maxWrong << RST << "  |  "
         << CYAN  << "Mode: " << difficulty << RST << "\n\n";

    cout << " Category: " << CYAN << category << RST << "\n\n Word:     ";
    for (char c : secret) {
        if (c == popLetter)        cout << CYAN << BOLD << "[" << c << "]" << RST;
        else if (guessed[c - 'A']) cout << GREEN << BOLD << " " << c << " " << RST;
        else if (gameOver)         cout << RED << BOLD << " " << c << " " << RST;
        else                       cout << DIM << " _ " << RST;
    }
    cout << "\n\n Alphabet:\n ";
    for (int i = 0; i < 26; i++) {
        char letter = 'A' + i;
        if (guessed[i]) {
            bool inWord = (secret.find(letter) != string::npos);
            cout << (inWord ? GREEN : RED) << letter << " " << RST;
        } else {
            cout << DIM << letter << " " << RST;
        }
        if (i == 12) cout << "\n ";
    }
    cout << "\n";

    if (!gameOver) {
        cout << DIM << "\n Type A-Z: Guess | Tab: Hint (-1 life) | Esc: Quit\n" << RST;
        if (!msg.empty()) cout << "\n " << msg << "\n";
    } else {
        cout << "\n " << msg << "\n\n ";
        if (menuBtn == 0)
            cout << BG_GREEN << BOLD << " [ REPLAY ] " << RST << "   " << DIM << "[ QUIT ]" << RST << "\n";
        else
            cout << DIM << " [ REPLAY ] " << RST << "   " << BG_RED << BOLD << "[ QUIT ]" << RST << "\n";
        cout << DIM << "\n Left/Right/Up/Down: Switch | Enter/Space: Confirm\n" << RST;
    }
    cout << flush;
}

void Hangman::playIntro() {
    cls();
    cout << BOLD << CYAN << "\n    H A N G M A N\n\n" << RST;
    vector<string> frames = {
        "    ┌─────────┐",
        "    │         │",
        "    │       " + CYAN + "╭───╮" + RST,
        "    │       " + CYAN + "│•_•│" + RST,
        "    │       " + CYAN + "╰─┬─╯" + RST,
        "    │         " + CYAN + "│" + RST,
        "    │        " + CYAN + "╱│╲" + RST,
        "    │        " + CYAN + "╱ ╲" + RST,
        "    │",
        "  ══╧═════════════"
    };
    for (const string& line : frames) {
        cout << line << "\n" << flush;
        sleepMs(60);
    }
    sleepMs(250);
}

void Hangman::animateCorrectLetter(char letter) {
    draw("", false, 0, 0, 0, letter, true);
    sleepMs(150);
    draw("", false, 0, 0, 0, 0, false);
}

void Hangman::animateWrongGuess() {
    int seq[] = {-1, 1, 0};
    for (int s : seq) {
        draw("", false, 0, s, wrong, 0, false);
        sleepMs(85);
    }
}

void Hangman::animateVictory() {
    string banners[] = {
        YELLOW + BOLD + "✨ 🏆 YOU GUESSED IT! 🏆 ✨" + RST,
        GREEN  + BOLD + "🎉 🏆 YOU GUESSED IT! 🏆 🎉" + RST,
        CYAN   + BOLD + "✨ 🏆 YOU GUESSED IT! 🏆 ✨" + RST
    };
    for (int i = 0; i < 6; i++) {
        draw(banners[i % 3], true, 0, 0, 0, 0, true);
        sleepMs(120);
    }
}

void Hangman::animateDefeat() {
    int sways[] = {-1, 1, -1, 1, 0};
    for (int s : sways) {
        draw(RED + BOLD + "💀 OUT OF LIVES! Word was: " + secret + RST, true, 0, s, 0, 0, false);
        sleepMs(110);
    }
}

void Hangman::useHint(string& status) {
    if (hintUsed) {
        status = YELLOW + "Hint already used this round!" + RST;
        return;
    }
    if (wrong >= maxWrong - 1) {
        status = RED + "Not enough lives left for a hint!" + RST;
        return;
    }
    vector<char> unguessed;
    for (char c : secret)
        if (!guessed[c - 'A']) unguessed.push_back(c);
    if (unguessed.empty()) return;

    char reveal = unguessed[std::rand() % unguessed.size()];
    guessed[reveal - 'A'] = true;
    wrong++;
    hintUsed = true;
    draw("", false, 0, 0, wrong, 0, false);
    sleepMs(120);
    animateCorrectLetter(reveal);
    status = CYAN + string("Hint revealed '") + reveal + "' (-1 life)" + RST;
}

string Hangman::selectFromMenu(const string& prompt, const vector<string>& items, int defaultIdx) {
    int idx = defaultIdx;
    int n = static_cast<int>(items.size());
    while (true) {
        cls();
        cout << BOLD << "=== TERMINAL HANGMAN ===\n\n " << prompt << "\n\n" << RST;
        for (int i = 0; i < n; i++) {
            if (i == idx) cout << BG_GREEN << BOLD << "  " << items[i] << "  " << RST << "\n";
            else          cout << "  " << items[i] << "\n";
        }
        cout << DIM << "\n Up/Down or Left/Right: Switch | Enter: Confirm | Esc: Quit\n" << RST << flush;

        InputEvent ev = getInstantInput();
        if (ev.act == A_QUIT) return "";
        if (ev.act == A_UP || ev.act == A_LEFT)        idx = (idx - 1 + n) % n;
        else if (ev.act == A_DOWN || ev.act == A_RIGHT) idx = (idx + 1) % n;
        else if (ev.act == A_SELECT) {
            if (items[idx] == "Quit") return "";
            return items[idx];
        }
    }
}

int Hangman::showMainMenu() {
    vector<string> items = {
        "Start",
        "Difficulty Level (" + difficulty + ")",
        "Help",
        "Quit"
    };
    int idx = 0;
    int n = static_cast<int>(items.size());
    while (true) {
        cls();
        cout << BOLD << CYAN << "=== TERMINAL HANGMAN ===\n\n" << RST;
        for (int i = 0; i < n; i++) {
            if (i == idx) cout << BG_GREEN << BOLD << " > " << items[i] << " " << RST << "\n";
            else          cout << "   " << items[i] << "\n";
        }
        cout << DIM << "\n Up/Down: Move | Enter/Space: Select | Esc: Quit\n" << RST << flush;

        InputEvent ev = getInstantInput();
        if (ev.act == A_QUIT) return 3;
        if (ev.act == A_UP || ev.act == A_LEFT)        idx = (idx - 1 + n) % n;
        else if (ev.act == A_DOWN || ev.act == A_RIGHT) idx = (idx + 1) % n;
        else if (ev.act == A_SELECT) return idx;
    }
}

void Hangman::showHelp() {
    cls();
    cout << BOLD << CYAN << "=== HANGMAN HELP ===\n\n" << RST
         << BOLD << "Goal:\n" << RST
         << "  Guess the hidden word one letter at a time before running out of lives.\n\n"
         << BOLD << "Difficulty Levels:\n" << RST
         << "  - " << GREEN  << "Easy"   << RST << "   : 8 lives\n"
         << "  - " << YELLOW << "Normal" << RST << " : 6 lives (default)\n"
         << "  - " << RED    << "Hard"   << RST << "   : 4 lives, longer words\n\n"
         << BOLD << "Controls:\n" << RST
         << "  - Type A-Z     : Guess a letter\n"
         << "  - Tab          : Reveal a hint (-1 life, once per round)\n"
         << "  - Esc          : Quit\n\n"
         << BG_GREEN << BOLD << " [ BACK ] " << RST << "\n" << flush;

    while (true) {
        InputEvent ev = getInstantInput();
        if (ev.act == A_SELECT || ev.act == A_QUIT) return;
    }
}

void Hangman::chooseDifficulty() {
    int def = 1;
    if (difficulty == "Easy") def = 0;
    else if (difficulty == "Hard") def = 2;

    string picked = selectFromMenu("Choose difficulty (Current: " + difficulty + "):",
                                   {"Easy", "Normal", "Hard", "Back"}, def);
    if (!picked.empty() && picked != "Back") {
        difficulty = picked;
    }
}

string Hangman::chooseCategory() {
    vector<string> cats;
    for (const auto& p : wordBank) cats.push_back(p.first);
    cats.push_back("Back");
    string picked = selectFromMenu("Choose a category:", cats, 0);
    if (picked == "Back") return "";
    return picked;
}

bool Hangman::endMenu(const string& resultMsg, bool happy) {
    int btn = 0;
    while (true) {
        draw(resultMsg, true, btn, 0, 0, 0, happy);
        InputEvent ev = getInstantInput();
        if (ev.act == A_LEFT || ev.act == A_RIGHT || ev.act == A_UP || ev.act == A_DOWN)
            btn = 1 - btn;
        else if (ev.act == A_SELECT) return (btn == 0);
        else if (ev.act == A_QUIT)   return false;
    }
}

void Hangman::run() {
    hideCursor();
    playIntro();
    while (true) {
        int menuChoice = showMainMenu();
        if (menuChoice == 3) { showCursor(); return; } // Quit
        if (menuChoice == 1) { chooseDifficulty(); continue; }
        if (menuChoice == 2) { showHelp(); continue; }

        while (true) {
            string chosenCat = chooseCategory();
            if (chosenCat.empty()) break; // Back to main menu

            resetRound(chosenCat);
            string status = "";
            bool replay = false;

            while (true) {
                draw(status);
                status = "";
                InputEvent ev = getInstantInput();
                if (ev.act == A_QUIT) { showCursor(); return; }

                if (ev.act == A_HINT) {
                    useHint(status);
                    if (isWordSolved()) {
                        wins++;
                        animateVictory();
                        string mode = (difficulty == "Hard") ? "  (HARD MODE!)" : "";
                        replay = endMenu(GREEN + BOLD + "🏆 YOU GUESSED IT! 🏆" + mode + RST, true);
                        break;
                    }
                    if (wrong >= maxWrong) {
                        losses++;
                        animateDefeat();
                        replay = endMenu(RED + BOLD + "💀 OUT OF LIVES! Word was: " + secret + RST, false);
                        break;
                    }
                    continue;
                }
                if (ev.act != A_LETTER) continue;

                int idx = ev.ch - 'A';
                if (guessed[idx]) {
                    status = YELLOW + string("Already guessed '") + ev.ch + "'!" + RST;
                    continue;
                }
                guessed[idx] = true;

                if (secret.find(ev.ch) != string::npos) {
                    animateCorrectLetter(ev.ch);
                    if (isWordSolved()) {
                        wins++;
                        animateVictory();
                        string mode = (difficulty == "Hard") ? "  (HARD MODE!)" : "";
                        replay = endMenu(GREEN + BOLD + "🏆 YOU GUESSED IT! 🏆" + mode + RST, true);
                        break;
                    }
                } else {
                    wrong++;
                    if (wrong >= maxWrong) {
                        losses++;
                        animateDefeat();
                        replay = endMenu(RED + BOLD + "💀 OUT OF LIVES! Word was: " + secret + RST, false);
                        break;
                    } else {
                        animateWrongGuess();
                    }
                }
            }
            if (!replay) break;
        }
    }
    showCursor();
}
