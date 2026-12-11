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

        cout << DIM << "\n  Up/Down: Move | Enter/Space: Select | Q: Exit\n" << RST << flush;

        Key k = getInstantKey();
        if (k == K_UP)        idx = (idx - 1 + n) % n;
        else if (k == K_DOWN) idx = (idx + 1) % n;
        else if (k == K_SELECT) return idx;
        else if (k == K_QUIT)   return -1;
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
    int expanded = -1; // Index of the book whose dropdown is open (-1 = none)
    int n = (int)books.size();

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

            // Drop-down details when selected with Enter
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

        cout << CYAN << "  └────────────────────────────────────────────┘\n" << RST << flush;

        Key k = getInstantKey();
        if (k == K_UP)        idx = (idx - 1 + n) % n;
        else if (k == K_DOWN) idx = (idx + 1) % n;
        else if (k == K_SELECT) {
            expanded = (expanded == idx) ? -1 : idx;
        } else if (k == K_QUIT) {
            return;
        }
    }
}

void pauseKey() {
    cout << DIM << "\nPress Enter/Space or Q to continue..." << RST << flush;
    while (true) {
        Key k = getInstantKey();
        if (k == K_SELECT || k == K_QUIT) break;
    }
}
