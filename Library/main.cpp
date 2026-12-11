#include "Library.h"
#include "colors.h"
#include "ui.h"

// Lets the user pick a patron using arrows; returns patron index, NAV_PREV, or NAV_QUIT
static int pickPatron(const Library& lib, const string& title) {
    const vector<Patron>& patrons = lib.getPatrons();
    if (patrons.empty()) {
        cls();
        cout << YELLOW << "No patrons in library.\n" << RST;
        return pausePrevQuit() ? NAV_PREV : NAV_QUIT;
    }
    vector<string> items;
    for (int i = 0; i < (int)patrons.size(); i++) {
        string label = patrons[i].getName() + " (Card: " + patrons[i].getCardNumber();
        if (patrons[i].owesFees()) label += ", Fees: " + to_string(patrons[i].getFees());
        label += ")";
        items.push_back(label);
    }
    return showMenu(title, items, true);
}

int main() {
    Library lib;

    // Sample starter data
    lib.addBook(Book("111", "Things Fall Apart", "Chinua Achebe", 1958, fiction));
    lib.addBook(Book("222", "Long Walk to Freedom", "Nelson Mandela", 1994, biography));
    lib.addBook(Book("333", "The Gruffalo", "Julia Donaldson", 1999, children));

    lib.addPatron(Patron("Alice", "C001"));
    lib.addPatron(Patron("Brian", "C002", 500));

    vector<string> menuItems = {
        "Browse Books (Arrows + Enter)",
        "List Patrons",
        "Add Book",
        "Add Patron",
        "Check Out Book(s)",
        "Return Book(s)",
        "Update Patron Fees",
        "Patrons Who Owe Fees",
        "Transaction History",
        "Exit"
    };

    while (true) {
        int choice = showMenu("LIBRARY MANAGEMENT", menuItems, false);
        if (choice == NAV_QUIT || choice == 9) break;

        cls();
        if (choice == 0) {
            if (!browseBooks(lib)) break;
        } else if (choice == 1) {
            cout << CYAN << BOLD << "=== PATRONS ===\n\n" << RST;
            lib.listPatrons();
            if (!pausePrevQuit()) break;
        } else if (choice == 2) {
            string isbn, title, author;
            int year = 0;
            bool quitProg = false;
            vector<string> summary;

            if (!promptText("ADD BOOK", summary, "ISBN:", isbn, quitProg)) {
                if (quitProg) break; else continue;
            }
            summary.push_back("ISBN   : " + isbn);

            if (!promptText("ADD BOOK", summary, "Title:", title, quitProg)) {
                if (quitProg) break; else continue;
            }
            summary.push_back("Title  : " + title);

            if (!promptText("ADD BOOK", summary, "Author:", author, quitProg)) {
                if (quitProg) break; else continue;
            }
            summary.push_back("Author : " + author);

            if (!promptInt("ADD BOOK", summary, "Copyright Year:", year, quitProg, "Example: 1994")) {
                if (quitProg) break; else continue;
            }

            vector<string> genres = {"Fiction", "Nonfiction", "Periodical", "Biography", "Children"};
            int g = showMenu("SELECT GENRE", genres, true);
            if (g == NAV_QUIT) break;
            if (g == NAV_PREV) continue;

            cls();
            lib.addBook(Book(isbn, title, author, year, (Genre)g));
            cout << GREEN << "Book added.\n" << RST;
            if (!pausePrevQuit()) break;
        } else if (choice == 3) {
            string name, card;
            int fees = 0;
            bool quitProg = false;
            vector<string> summary;

            if (!promptText("ADD PATRON", summary, "Name:", name, quitProg)) {
                if (quitProg) break; else continue;
            }
            summary.push_back("Name : " + name);

            if (!promptText("ADD PATRON", summary, "Card Number:", card, quitProg)) {
                if (quitProg) break; else continue;
            }
            summary.push_back("Card : " + card);

            if (!promptInt("ADD PATRON", summary, "Initial Fees:", fees, quitProg, "Enter 0 if no fees")) {
                if (quitProg) break; else continue;
            }

            cls();
            lib.addPatron(Patron(name, card, fees));
            cout << GREEN << "Patron added.\n" << RST;
            if (!pausePrevQuit()) break;
        } else if (choice == 4) {
            int pIdx = pickPatron(lib, "CHECK OUT: SELECT PATRON");
            if (pIdx == NAV_QUIT) break;
            if (pIdx == NAV_PREV) continue;

            const vector<Book>& allBooks = lib.getBooks();
            vector<Book> availBooks;
            vector<string> availLabels;
            for (int i = 0; i < (int)allBooks.size(); i++) {
                if (!allBooks[i].isCheckedOut()) {
                    availBooks.push_back(allBooks[i]);
                    availLabels.push_back(allBooks[i].getTitle() + " (ISBN: " + allBooks[i].getIsbn() + ")");
                }
            }
            if (availLabels.empty()) {
                cls();
                cout << YELLOW << "No available books to check out.\n" << RST;
                if (!pausePrevQuit()) break;
                continue;
            }

            bool quitProg = false;
            vector<int> picks = selectMultiple("SELECT BOOK(S) TO CHECK OUT", availLabels, quitProg);
            if (quitProg) break;
            if (picks.empty()) continue;

            Patron chosenPatron = lib.getPatrons()[pIdx];
            vector<string> summary = {
                "Patron : " + chosenPatron.getName(),
                "Books  : " + to_string(picks.size()) + " selected"
            };
            Date d;
            if (!promptDate("CHECK OUT BOOK(S)", summary, d, quitProg)) {
                if (quitProg) break; else continue;
            }

            cls();
            cout << CYAN << BOLD << "=== CHECK OUT RESULT ===\n\n" << RST;
            for (int i = 0; i < (int)picks.size(); i++) {
                lib.checkOut(availBooks[picks[i]], chosenPatron, d);
            }
            if (!pausePrevQuit()) break;
        } else if (choice == 5) {
            int pIdx = pickPatron(lib, "RETURN: SELECT PATRON");
            if (pIdx == NAV_QUIT) break;
            if (pIdx == NAV_PREV) continue;

            const vector<Book>& allBooks = lib.getBooks();
            vector<Book> outBooks;
            vector<string> outLabels;
            for (int i = 0; i < (int)allBooks.size(); i++) {
                if (allBooks[i].isCheckedOut()) {
                    outBooks.push_back(allBooks[i]);
                    outLabels.push_back(allBooks[i].getTitle() + " (ISBN: " + allBooks[i].getIsbn() + ")");
                }
            }
            if (outLabels.empty()) {
                cls();
                cout << YELLOW << "No checked-out books to return.\n" << RST;
                if (!pausePrevQuit()) break;
                continue;
            }

            bool quitProg = false;
            vector<int> picks = selectMultiple("SELECT BOOK(S) TO RETURN", outLabels, quitProg);
            if (quitProg) break;
            if (picks.empty()) continue;

            Patron chosenPatron = lib.getPatrons()[pIdx];
            vector<string> summary = {
                "Patron : " + chosenPatron.getName(),
                "Books  : " + to_string(picks.size()) + " selected"
            };
            Date d;
            if (!promptDate("RETURN BOOK(S)", summary, d, quitProg)) {
                if (quitProg) break; else continue;
            }

            cls();
            cout << CYAN << BOLD << "=== RETURN RESULT ===\n\n" << RST;
            for (int i = 0; i < (int)picks.size(); i++) {
                lib.checkIn(outBooks[picks[i]], chosenPatron, d);
            }
            if (!pausePrevQuit()) break;
        } else if (choice == 6) {
            int pIdx = pickPatron(lib, "UPDATE FEES: SELECT PATRON");
            if (pIdx == NAV_QUIT) break;
            if (pIdx == NAV_PREV) continue;

            Patron p = lib.getPatrons()[pIdx];
            vector<string> summary = {
                "Patron       : " + p.getName(),
                "Current Fees : " + to_string(p.getFees())
            };
            int fees = 0;
            bool quitProg = false;
            if (!promptInt("UPDATE PATRON FEES", summary, "New Fees:", fees, quitProg)) {
                if (quitProg) break; else continue;
            }

            cls();
            if (lib.setPatronFees(p.getCardNumber(), fees))
                cout << GREEN << "Fees updated.\n" << RST;
            else
                cout << RED << "Patron not found.\n" << RST;
            if (!pausePrevQuit()) break;
        } else if (choice == 7) {
            cout << CYAN << BOLD << "=== PATRONS WHO OWE FEES ===\n\n" << RST;
            vector<string> owed = lib.patronsWithFees();
            if (owed.empty()) {
                cout << GREEN << "No patrons owe fees.\n" << RST;
            } else {
                for (int i = 0; i < (int)owed.size(); i++)
                    cout << RED << "- " << owed[i] << RST << "\n";
            }
            if (!pausePrevQuit()) break;
        } else if (choice == 8) {
            cout << CYAN << BOLD << "=== TRANSACTION HISTORY ===\n\n" << RST;
            lib.listTransactions();
            if (!pausePrevQuit()) break;
        }
    }

    cls();
    cout << CYAN << "Goodbye!\n" << RST;
    return 0;
}
