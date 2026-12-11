#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <thread>
#include <algorithm>
using namespace std;

// ---------- ANSI styling ----------
static const string BOLD     = "\033[1m";
static const string DIM      = "\033[2m";
static const string RST      = "\033[0m";
static const string RED      = "\033[31m";
static const string GREEN    = "\033[32m";
static const string YELLOW   = "\033[33m";
static const string CYAN     = "\033[36m";
static const string BG_GREEN = "\033[42m\033[30m";
static const string BG_RED   = "\033[41m\033[37m";

// ---------- Input ----------
enum Action {
    A_NONE, A_LETTER, A_HINT, A_SELECT, A_QUIT,
    A_LEFT, A_RIGHT, A_UP, A_DOWN, A_NUM
};
struct InputEvent { Action act = A_NONE; char ch = 0; };

// ---------- Utilities ----------
static void cls()           { cout << "\033[2J\033[1;1H"; }
static void hideCursor()    { cout << "\033[?25l" << flush; }
static void showCursor()    { cout << "\033[?25h" << flush; }
static void sleepMs(int ms) { this_thread::sleep_for(chrono::milliseconds(ms)); }

#ifdef _WIN32
#include <conio.h>
static InputEvent getInstantInput() {
    InputEvent ev; int c = _getch();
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
#include <termios.h>
#include <unistd.h>
static InputEvent getInstantInput() {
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
        ev.act = A_QUIT; return ev;
    }
    if (c == '\t')             { ev.act = A_HINT;   return ev; }
    if (c == '\n' || c == ' ') { ev.act = A_SELECT; return ev; }
    if (c >= '1' && c <= '9')  { ev.act = A_NUM; ev.ch = (char)c; return ev; }
    if (c >= 'a' && c <= 'z')  c -= 32;
    if (c >= 'A' && c <= 'Z')  { ev.act = A_LETTER; ev.ch = (char)c; }
    return ev;
}
#endif

// ============================================================
//  Hangman game
// ============================================================
class Hangman {
    int maxWrong = 6;                // set per-round from difficulty
    string secret, category;
    string difficulty = "Normal";    // Easy / Normal / Hard
    vector<bool> guessed;
    int  wrong = 0, wins = 0, losses = 0;
    bool hintUsed = false;

    vector<pair<string, vector<string>>> wordBank = {
        {"Animals",   {"ELEPHANT","GIRAFFE","DOLPHIN","PENGUIN","TIGER"}},
        {"Fruits",    {"BANANA","ORANGE","MANGO","CHERRY","GRAPE"}},
        {"Countries", {"BRAZIL","CANADA","JAPAN","EGYPT","KENYA"}},
    };

    void resetRound(const string &cat) {
        category = cat; hintUsed = false; wrong = 0;
        guessed.assign(26, false);

        // Difficulty affects lives and word pool
        if (difficulty == "Easy")      maxWrong = 8;
        else if (difficulty == "Hard") maxWrong = 4;
        else                           maxWrong = 6;

        for (auto &p : wordBank)
            if (p.first == cat && !p.second.empty()) {
                vector<string> pool;
                for (auto &w : p.second) {
                    if (difficulty == "Hard" && w.size() < 6) continue;
                    pool.push_back(w);
                }
                if (pool.empty()) pool = p.second;
                secret = pool[rand() % pool.size()];
                return;
            }
        secret = "HANGMAN";
    }

    bool isWordSolved() const {
        for (char c : secret) if (!guessed[c - 'A']) return false;
        return true;
    }

    // ---------- Face scales with danger (wrong / maxWrong) ----------
    string faceFor(int w, bool happy) const {
        if (happy)         return "^_^";
        if (w >= maxWrong) return "x_x";
        double pct = (double)w / maxWrong;
        if (pct < 0.15) return "•_•";
        if (pct < 0.35) return "•‿•";
        if (pct < 0.55) return "⊙_⊙";
        if (pct < 0.75) return "o_o";
        return "O_O";
    }

    // ---------- Chibi gallows ----------
    // Body parts INVISIBLE until earned. Head at wrong>=1, body>=2,
    // arms>=3, legs>=4. Only the newest part flashes during animation.
    void drawGallows(int sway = 0, int flashStage = 0, bool happy = false) {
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

        // HEAD (wrong >= 1) — chin ┬ at col 14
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

        // BODY stub (wrong >= 2) — │ directly under chin (col 14)
        if (wrong >= 2) {
            string c = colorFor(2);
            cout << "    │         " << c << "│" << RST << "\n";
        } else {
            cout << "    │\n";
        }

        // ARMS (wrong >= 3) — middle │ at col 14
        if (wrong >= 3) {
            string c = colorFor(3);
            cout << "    │        " << c << "╱│╲" << RST << "\n";
        } else {
            cout << "    │\n";
        }

        // LEGS (wrong >= 4) — centered on col 14, sway shifts them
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

    void draw(string msg = "", bool gameOver = false, int menuBtn = 0,
              int sway = 0, int flashStage = 0, char popLetter = 0, bool happy = false) {
        cls();
        cout << BOLD << "H A N G M A N\n" << RST;

        drawGallows(sway, flashStage, happy);

        cout << "\n" << BOLD << "=== TERMINAL HANGMAN ===" << RST << "\n"
             << GREEN << "Wins: " << wins << RST << "  |  "
             << RED   << "Losses: " << losses << RST << "  |  "
             << YELLOW<< "Lives: " << (maxWrong - wrong) << "/" << maxWrong << RST << "  |  "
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

    // ---------- animations ----------
    void playIntro() {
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
        for (const string &line : frames) { cout << line << "\n" << flush; sleepMs(60); }
        sleepMs(250);
    }

    void animateCorrectLetter(char letter) {
        draw("", false, 0, 0, 0, letter, true);
        sleepMs(150);
        draw("", false, 0, 0, 0, 0, false);
    }

    void animateWrongGuess() {
        int seq[] = {-1, 1, 0};
        for (int s : seq) { draw("", false, 0, s, wrong, 0, false); sleepMs(85); }
    }

    void animateVictory() {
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

    void animateDefeat() {
        int sways[] = {-1, 1, -1, 1, 0};
        for (int s : sways) {
            draw(RED + BOLD + "💀 OUT OF LIVES! Word was: " + secret + RST, true, 0, s, 0, 0, false);
            sleepMs(110);
        }
    }

    // ---------- gameplay ----------
    void useHint(string &status) {
        if (hintUsed) { status = YELLOW + "Hint already used this round!" + RST; return; }
        if (wrong >= maxWrong - 1) { status = RED + "Not enough lives left for a hint!" + RST; return; }
        vector<char> unguessed;
        for (char c : secret) if (!guessed[c - 'A']) unguessed.push_back(c);
        if (unguessed.empty()) return;
        char reveal = unguessed[rand() % unguessed.size()];
        guessed[reveal - 'A'] = true;
        wrong++; hintUsed = true;
        draw("", false, 0, 0, wrong, 0, false);
        sleepMs(120);
        animateCorrectLetter(reveal);
        status = CYAN + string("Hint revealed '") + reveal + "' (-1 life)" + RST;
    }

    // ---------- menus ----------
    string chooseDifficulty() {
        vector<string> diffs = {"Easy", "Normal", "Hard", "Quit"};
        int idx = 1;  // default Normal
        while (true) {
            cls();
            cout << BOLD << "=== TERMINAL HANGMAN ===\n\n Choose difficulty:\n\n" << RST;
            for (int i = 0; i < (int)diffs.size(); i++) {
                if (i == idx) cout << BG_GREEN << BOLD << "  " << diffs[i] << "  " << RST << "\n";
                else          cout << "  " << diffs[i] << "\n";
            }
            cout << DIM << "\n Up/Down or Left/Right: Switch | Enter: Confirm | Esc: Quit\n" << RST << flush;
            InputEvent ev = getInstantInput();
            if (ev.act == A_QUIT) return "";
            if (ev.act == A_UP)         idx = (idx - 1 + diffs.size()) % diffs.size();
            else if (ev.act == A_DOWN)  idx = (idx + 1) % diffs.size();
            else if (ev.act == A_LEFT)  idx = (idx - 1 + diffs.size()) % diffs.size();
            else if (ev.act == A_RIGHT) idx = (idx + 1) % diffs.size();
            else if (ev.act == A_SELECT) {
                if (diffs[idx] == "Quit") return "";
                return diffs[idx];
            }
        }
    }

    string chooseCategory() {
        vector<string> cats;
        for (auto &p : wordBank) cats.push_back(p.first);
        cats.push_back("Quit");
        int idx = 0;
        while (true) {
            cls();
            cout << BOLD << "=== TERMINAL HANGMAN ===\n\n Choose a category:\n\n" << RST;
            for (int i = 0; i < (int)cats.size(); i++) {
                if (i == idx) cout << BG_GREEN << BOLD << "  " << cats[i] << "  " << RST << "\n";
                else          cout << "  " << cats[i] << "\n";
            }
            cout << DIM << "\n Up/Down or Left/Right: Switch | Enter: Confirm | Esc: Quit\n" << RST << flush;
            InputEvent ev = getInstantInput();
            if (ev.act == A_QUIT) return "";
            if (ev.act == A_UP)         idx = (idx - 1 + cats.size()) % cats.size();
            else if (ev.act == A_DOWN)  idx = (idx + 1) % cats.size();
            else if (ev.act == A_LEFT)  idx = (idx - 1 + cats.size()) % cats.size();
            else if (ev.act == A_RIGHT) idx = (idx + 1) % cats.size();
            else if (ev.act == A_SELECT) {
                if (cats[idx] == "Quit") return "";
                return cats[idx];
            }
        }
    }

    bool endMenu(string resultMsg, bool happy = false) {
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

public:
    Hangman() { srand((unsigned)time(nullptr)); }

    void run() {
        hideCursor();
        playIntro();
        while (true) {
            // NEW: pick difficulty first
            string diff = chooseDifficulty();
            if (diff.empty()) { showCursor(); return; }
            difficulty = diff;

            string chosenCat = chooseCategory();
            if (chosenCat.empty()) { showCursor(); return; }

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
                        wins++; animateVictory();
                        string mode = (difficulty == "Hard") ? "  (HARD MODE!)" : "";
                        replay = endMenu(GREEN + BOLD + "🏆 YOU GUESSED IT! 🏆" + mode + RST, true);
                        break;
                    }
                    if (wrong >= maxWrong) {
                        losses++; animateDefeat();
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
                        wins++; animateVictory();
                        string mode = (difficulty == "Hard") ? "  (HARD MODE!)" : "";
                        replay = endMenu(GREEN + BOLD + "🏆 YOU GUESSED IT! 🏆" + mode + RST, true);
                        break;
                    }
                } else {
                    wrong++;
                    if (wrong >= maxWrong) {
                        losses++; animateDefeat();
                        replay = endMenu(RED + BOLD + "💀 OUT OF LIVES! Word was: " + secret + RST, false);
                        break;
                    } else {
                        animateWrongGuess();
                    }
                }
            }
            if (!replay) break;
        }
        showCursor();
    }
};

int main() {
    Hangman game;
    game.run();
    cout << "\033[2J\033[1;1HThanks for playing Hangman!\n";
    return 0;
}