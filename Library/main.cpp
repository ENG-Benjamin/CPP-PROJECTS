#include "Library.h"
#include "colors.h"
#include "ui.h"
#include <sstream>

// Reads a line; returns false if the user types "back"
static bool readLineOrBack(const string& prompt, string& out) {
    cout << prompt;
    getline(cin, out);
    if (out == "back" || out == "BACK" || out == "Back") return false;
    return true;
}

// Reads an integer; returns false if the user types "back"
static bool readIntOrBack(const string& prompt, int& out) {
    while (true) {
        string line;
        if (!readLineOrBack(prompt, line)) return false;
        stringstream ss(line);
        if (ss >> out && ss.eof()) return true;
        cout << RED << "Invalid number. Try again (or type 'back'):\n" << RST;
    }
}

// Reads a date in DD MM YYYY format with clear instructions and validation; returns false on "back"
static bool readDateOrBack(Date& d) {
    cout << YELLOW << "Date format: DD MM YYYY (day month year separated by spaces, e.g. 11 12 2026)\n" << RST;
    while (true) {
        string line;
        if (!readLineOrBack("Enter date (DD MM YYYY) or 'back': ", line)) return false;

        stringstream ss(line);
        if (ss >> d.day >> d.month >> d.year && ss.eof()) {
            if (d.day >= 1 && d.day <= 31 && d.month >= 1 && d.month <= 12 && d.year >= 1900 && d.year <= 2100) {
                return true;
            }
        }
        cout << RED << "Invalid date! Use DD MM YYYY (e.g. 11 12 2026), or type 'back'.\n" << RST;
    }
}

// Lets the user pick a patron using arrows; returns -1 if Back/Quit is chosen
static int pickPatron(const Library& lib, const string& title) {
    const vector<Patron>& patrons = lib.getPatrons();
    if (patrons.empty()) {
        cls();
        cout << YELLOW << "No patrons in library.\n" << RST;
        pauseKey();
        return -1;
    }
    vector<string> items;
    for (int i = 0; i < (int)patrons.size(); i++) {
        string label = patrons[i].getName() + " (Card: " + patrons[i].getCardNumber();
        if (patrons[i].owesFees()) label += ", Fees: " + to_string(patrons[i].getFees());
        label += ")";
        items.push_back(label);
    }
    items.push_back("Back");

    int pick = showMenu(title, items);
    if (pick == -1 || pick == (int)patrons.size()) return -1;
    return pick;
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
        int choice = showMenu("LIBRARY MANAGEMENT", menuItems);
        if (choice == -1 || choice == 9) break;

        cls();
        if (choice == 0) {
            browseBooks(lib);
        } else if (choice == 1) {
            cout << CYAN << BOLD << "=== PATRONS ===\n\n" << RST;
            lib.listPatrons();
            pauseKey();
        } else if (choice == 2) {
            cout << CYAN << BOLD << "=== ADD BOOK ===\n" << RST;
            cout << DIM << "(Type 'back' at any prompt to cancel)\n\n" << RST;
            string isbn, title, author;
            int year;
            if (!readLineOrBack("ISBN: ", isbn)) continue;
            if (!readLineOrBack("Title: ", title)) continue;
            if (!readLineOrBack("Author: ", author)) continue;
            if (!readIntOrBack("Copyright year (e.g. 1994): ", year)) continue;

            vector<string> genres = {"Fiction", "Nonfiction", "Periodical", "Biography", "Children", "Back"};
            int g = showMenu("SELECT GENRE", genres);
            if (g == -1 || g == 5) continue;

            cls();
            lib.addBook(Book(isbn, title, author, year, (Genre)g));
            cout << GREEN << "Book added.\n" << RST;
            pauseKey();
        } else if (choice == 3) {
            cout << CYAN << BOLD << "=== ADD PATRON ===\n" << RST;
            cout << DIM << "(Type 'back' at any prompt to cancel)\n\n" << RST;
            string name, card;
            int fees;
            if (!readLineOrBack("Name: ", name)) continue;
            if (!readLineOrBack("Card number: ", card)) continue;
            if (!readIntOrBack("Initial fees (0 if none): ", fees)) continue;

            lib.addPatron(Patron(name, card, fees));
            cout << GREEN << "Patron added.\n" << RST;
            pauseKey();
        } else if (choice == 4) {
            int pIdx = pickPatron(lib, "CHECK OUT: SELECT PATRON");
            if (pIdx == -1) continue;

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
                pauseKey();
                continue;
            }

            vector<int> picks = selectMultiple("SELECT BOOK(S) TO CHECK OUT", availLabels);
            if (picks.empty()) continue;

            cls();
            cout << CYAN << BOLD << "=== CHECK OUT BOOK(S) ===\n\n" << RST;
            Date d;
            if (!readDateOrBack(d)) continue;

            Patron chosenPatron = lib.getPatrons()[pIdx];
            for (int i = 0; i < (int)picks.size(); i++) {
                lib.checkOut(availBooks[picks[i]], chosenPatron, d);
            }
            pauseKey();
        } else if (choice == 5) {
            int pIdx = pickPatron(lib, "RETURN: SELECT PATRON");
            if (pIdx == -1) continue;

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
                pauseKey();
                continue;
            }

            vector<int> picks = selectMultiple("SELECT BOOK(S) TO RETURN", outLabels);
            if (picks.empty()) continue;

            cls();
            cout << CYAN << BOLD << "=== RETURN BOOK(S) ===\n\n" << RST;
            Date d;
            if (!readDateOrBack(d)) continue;

            Patron chosenPatron = lib.getPatrons()[pIdx];
            for (int i = 0; i < (int)picks.size(); i++) {
                lib.checkIn(outBooks[picks[i]], chosenPatron, d);
            }
            pauseKey();
        } else if (choice == 6) {
            int pIdx = pickPatron(lib, "UPDATE FEES: SELECT PATRON");
            if (pIdx == -1) continue;

            cls();
            Patron p = lib.getPatrons()[pIdx];
            cout << CYAN << BOLD << "=== UPDATE FEES: " << p.getName() << " ===\n" << RST;
            cout << "Current fees: " << p.getFees() << "\n";
            int fees;
            if (!readIntOrBack("New fees (or 'back'): ", fees)) continue;

            if (lib.setPatronFees(p.getCardNumber(), fees))
                cout << GREEN << "Fees updated.\n" << RST;
            else
                cout << RED << "Patron not found.\n" << RST;
            pauseKey();
        } else if (choice == 7) {
            cout << CYAN << BOLD << "=== PATRONS WHO OWE FEES ===\n\n" << RST;
            vector<string> owed = lib.patronsWithFees();
            if (owed.empty()) {
                cout << GREEN << "No patrons owe fees.\n" << RST;
            } else {
                for (int i = 0; i < (int)owed.size(); i++)
                    cout << RED << "- " << owed[i] << RST << "\n";
            }
            pauseKey();
        } else if (choice == 8) {
            cout << CYAN << BOLD << "=== TRANSACTION HISTORY ===\n\n" << RST;
            lib.listTransactions();
            pauseKey();
        }
    }

    cls();
    cout << CYAN << "Goodbye!\n" << RST;
    return 0;
}
