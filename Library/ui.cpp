#include "ui.h"
#include "colors.h"
#include "input.h"
#include <iostream>

static string genreName(Genre g) {
    string names[] = {"Fiction", "Nonfiction", "Periodical", "Biography", "Children"};
    return names[g];
}

int showMenu(const string& title, const vector<string>& items) {
    int idx = 0;
    int n = (int)items.size();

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

        cout << DIM << "\n  Up/Down: Move | Enter/Space: Select | Q: Back/Exit\n" << RST << flush;

        Key k = getInstantKey();
        if (k == K_UP)        idx = (idx - 1 + n) % n;
        else if (k == K_DOWN) idx = (idx + 1) % n;
        else if (k == K_SELECT || k == K_SPACE) return idx;
        else if (k == K_QUIT)   return -1;
    }
}

vector<int> selectMultiple(const string& title, const vector<string>& items) {
    int n = (int)items.size();
    vector<bool> checked(n, false);
    int idx = 0;
    int totalRows = n + 2; // items + Confirm + Back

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
        // Confirm row (index n)
        if (idx == n) cout << "  " << BG_GREEN << BOLD << " [ Confirm Selection ] " << RST << "\n";
        else          cout << "   " << GREEN << "[ Confirm Selection ]" << RST << "\n";

        // Back row (index n + 1)
        if (idx == n + 1) cout << "  " << BG_CYAN << BOLD << " [ Back ] " << RST << "\n";
        else              cout << "   " << YELLOW << "[ Back ]" << RST << "\n";

        cout << DIM << "\n  Up/Down: Move | Space: Toggle | Enter: Select/Confirm | Q: Back\n" << RST << flush;

        Key k = getInstantKey();
        if (k == K_UP)        idx = (idx - 1 + totalRows) % totalRows;
        else if (k == K_DOWN) idx = (idx + 1) % totalRows;
        else if (k == K_SPACE) {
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
                return {};
            }
        } else if (k == K_QUIT) {
            return {};
        }
    }
}

void browseBooks(const Library& lib) {
    const vector<Book>& books = lib.getBooks();
    if (books.empty()) {
        cls();
        cout << YELLOW << "No books in library.\n" << RST;
        pauseKey();
        return;
    }

    int idx = 0;
    int expanded = -1;
    int n = (int)books.size();
    int totalRows = n + 1; // books + Back

    while (true) {
        cls();
        cout << CYAN << BOLD << "  === LIBRARY BOOKS ===\n" << RST;
        cout << DIM << "  Up/Down: Move | Enter: Toggle Details | Q: Back\n\n" << RST;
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
        if (idx == n) cout << "  " << BG_CYAN << BOLD << " [ Back ] " << RST << "\n";
        else          cout << "   " << YELLOW << "[ Back ]" << RST << "\n";
        cout << flush;

        Key k = getInstantKey();
        if (k == K_UP)        idx = (idx - 1 + totalRows) % totalRows;
        else if (k == K_DOWN) idx = (idx + 1) % totalRows;
        else if (k == K_SELECT || k == K_SPACE) {
            if (idx == n) return;
            expanded = (expanded == idx) ? -1 : idx;
        } else if (k == K_QUIT) {
            return;
        }
    }
}

void pauseKey() {
    cout << DIM << "\nPress Enter, Space, or Q to go back..." << RST << flush;
    while (true) {
        Key k = getInstantKey();
        if (k == K_SELECT || k == K_SPACE || k == K_QUIT) break;
    }
}
