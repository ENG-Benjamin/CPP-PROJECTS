#include "ui.h"
#include "colors.h"
#include "input.h"
#include <iostream>

static string genreName(Genre g) {
    string names[] = {"Fiction", "Nonfiction", "Periodical", "Biography", "Children"};
    return names[g];
}

// Renders two side-by-side buttons: [ PREVIOUS ] and [ QUIT ]
// activeBtn: 0 = PREVIOUS, 1 = QUIT, -1 = neither highlighted
static void drawPrevQuitButtons(int activeBtn) {
    cout << "  ";
    if (activeBtn == 0) cout << BG_GREEN << BOLD << " [ PREVIOUS ] " << RST;
    else                cout << DIM << " [ PREVIOUS ] " << RST;
    cout << "   ";
    if (activeBtn == 1) cout << "\033[41;97m" << BOLD << " [ QUIT ] " << RST;
    else                cout << DIM << " [ QUIT ] " << RST;
    cout << "\n";
}

int showMenu(const string& title, const vector<string>& items, bool showPrevQuit) {
    int idx = 0;
    int n = (int)items.size();
    int totalRows = showPrevQuit ? (n + 1) : n;
    int bottomBtn = 0; // 0 = PREVIOUS, 1 = QUIT

    while (true) {
        cls();
        cout << CYAN << BOLD
             << "╔══════════════════════════════════════╗\n"
             << "║  " << title;
        for (int i = (int)title.size(); i < 36; i++) cout << " ";
        cout << "║\n"
             << "╚══════════════════════════════════════╝\n\n" << RST;

        for (int i = 0; i < n; i++) {
            if (i == idx) {
                cout << "  " << BG_CYAN << BOLD << " > " << items[i] << " " << RST << "\n";
            } else {
                cout << "    " << items[i] << "\n";
            }
        }

        if (showPrevQuit) {
            cout << "\n";
            drawPrevQuitButtons(idx == n ? bottomBtn : -1);
            cout << DIM << "\n  Up/Down/Left/Right: Move | Enter/Space: Select | Q: Quit\n" << RST << flush;
        } else {
            cout << DIM << "\n  Up/Down: Move | Enter/Space: Select | Q: Quit\n" << RST << flush;
        }

        Key k = getInstantKey();
        if (k == K_UP)        idx = (idx - 1 + totalRows) % totalRows;
        else if (k == K_DOWN) idx = (idx + 1) % totalRows;
        else if (showPrevQuit && idx == n && (k == K_LEFT || k == K_RIGHT)) {
            bottomBtn = 1 - bottomBtn;
        } else if (k == K_SELECT || k == K_SPACE) {
            if (showPrevQuit && idx == n) {
                return (bottomBtn == 0) ? NAV_PREV : NAV_QUIT;
            }
            return idx;
        } else if (k == K_QUIT) {
            return NAV_QUIT;
        }
    }
}

vector<int> selectMultiple(const string& title, const vector<string>& items, bool& quitProgram) {
    quitProgram = false;
    int n = (int)items.size();
    vector<bool> checked(n, false);
    int idx = 0;
    int totalRows = n + 2; // items + Confirm row + Prev/Quit row
    int bottomBtn = 0;     // 0 = PREVIOUS, 1 = QUIT

    while (true) {
        cls();
        cout << CYAN << BOLD
             << "╔══════════════════════════════════════╗\n"
             << "║  " << title;
        for (int i = (int)title.size(); i < 36; i++) cout << " ";
        cout << "║\n"
             << "╚══════════════════════════════════════╝\n\n" << RST;

        for (int i = 0; i < n; i++) {
            string box = checked[i] ? "[x] " : "[ ] ";
            if (i == idx) {
                cout << "  " << BG_CYAN << BOLD << " " << box << items[i] << " " << RST << "\n";
            } else {
                cout << "   " << (checked[i] ? GREEN : DIM) << box << RST << items[i] << "\n";
            }
        }

        cout << "\n";
        if (idx == n) cout << "  " << BG_GREEN << BOLD << " [ CONFIRM SELECTION ] " << RST << "\n\n";
        else          cout << "   " << GREEN << "[ CONFIRM SELECTION ]" << RST << "\n\n";

        drawPrevQuitButtons(idx == n + 1 ? bottomBtn : -1);
        cout << DIM << "\n  Up/Down/Left/Right: Move | Space: Toggle | Enter: Select | Q: Quit\n" << RST << flush;

        Key k = getInstantKey();
        if (k == K_UP)        idx = (idx - 1 + totalRows) % totalRows;
        else if (k == K_DOWN) idx = (idx + 1) % totalRows;
        else if (idx == n + 1 && (k == K_LEFT || k == K_RIGHT)) {
            bottomBtn = 1 - bottomBtn;
        } else if (k == K_SPACE) {
            if (idx < n) checked[idx] = !checked[idx];
        } else if (k == K_SELECT) {
            if (idx < n) {
                checked[idx] = !checked[idx];
            } else if (idx == n) {
                vector<int> selected;
                for (int i = 0; i < n; i++)
                    if (checked[i]) selected.push_back(i);
                return selected;
            } else {
                if (bottomBtn == 1) quitProgram = true;
                return {};
            }
        } else if (k == K_QUIT) {
            quitProgram = true;
            return {};
        }
    }
}

bool browseBooks(const Library& lib) {
    const vector<Book>& books = lib.getBooks();
    if (books.empty()) {
        cls();
        cout << YELLOW << "No books in library.\n" << RST;
        return pausePrevQuit();
    }

    int idx = 0;
    int expanded = -1;
    int n = (int)books.size();
    int totalRows = n + 1; // books + Prev/Quit bottom bar
    int bottomBtn = 0;     // 0 = PREVIOUS, 1 = QUIT

    while (true) {
        cls();
        cout << CYAN << BOLD << "  === LIBRARY BOOKS ===\n" << RST;
        cout << DIM << "  Up/Down/Left/Right: Move | Enter: Toggle/Select | Q: Quit\n\n" << RST;
        cout << CYAN << "  ┌────────────────────────────────────────────┐\n" << RST;

        for (int i = 0; i < n; i++) {
            bool sel = (i == idx);
            bool open = (i == expanded);
            string marker = open ? "▼ " : "▶ ";

            cout << CYAN << "  │ " << RST;
            if (sel) {
                cout << BG_CYAN << BOLD << " " << marker << books[i].getTitle() << " " << RST;
            } else {
                cout << YELLOW << marker << books[i].getTitle() << RST;
            }
            cout << "\n";

            if (open) {
                cout << CYAN << "  │   ┌──────────────────────────────────────┐\n" << RST;
                cout << CYAN << "  │   │ " << RST << BOLD << "Author   : " << RST << books[i].getAuthor() << "\n";
                cout << CYAN << "  │   │ " << RST << BOLD << "ISBN     : " << RST << books[i].getIsbn() << "\n";
                cout << CYAN << "  │   │ " << RST << BOLD << "Year     : " << RST << books[i].getCopyright() << "\n";
                cout << CYAN << "  │   │ " << RST << BOLD << "Genre    : " << RST << genreName(books[i].getGenre()) << "\n";
                cout << CYAN << "  │   │ " << RST << BOLD << "Status   : " << RST
                     << (books[i].isCheckedOut() ? RED + "Checked Out" : GREEN + "Available") << RST << "\n";
                cout << CYAN << "  │   └──────────────────────────────────────┘\n" << RST;
            }
        }

        cout << CYAN << "  └────────────────────────────────────────────┘\n\n" << RST;
        drawPrevQuitButtons(idx == n ? bottomBtn : -1);
        cout << flush;

        Key k = getInstantKey();
        if (k == K_UP)        idx = (idx - 1 + totalRows) % totalRows;
        else if (k == K_DOWN) idx = (idx + 1) % totalRows;
        else if (idx == n && (k == K_LEFT || k == K_RIGHT)) {
            bottomBtn = 1 - bottomBtn;
        } else if (k == K_SELECT || k == K_SPACE) {
            if (idx == n) return (bottomBtn == 0);
            expanded = (expanded == idx) ? -1 : idx;
        } else if (k == K_QUIT) {
            return false;
        }
    }
}

bool pausePrevQuit() {
    int btn = 0; // 0 = PREVIOUS, 1 = QUIT
    cout << "\n";
    while (true) {
        cout << "\r";
        drawPrevQuitButtons(btn);
        cout << DIM << "  Left/Right: Switch | Enter: Confirm" << RST << "\r" << flush;

        Key k = getInstantKey();
        if (k == K_LEFT || k == K_RIGHT || k == K_UP || k == K_DOWN) {
            btn = 1 - btn;
            cout << "\033[1A\r";
        } else if (k == K_SELECT || k == K_SPACE) {
            cout << "\n";
            return (btn == 0);
        } else if (k == K_QUIT) {
            cout << "\n";
            return false;
        } else {
            cout << "\033[1A\r";
        }
    }
}
