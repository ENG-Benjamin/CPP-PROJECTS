#include "Library.h"
#include "colors.h"
#include "ui.h"
#include <limits>

static void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static Date readDate() {
    Date d;
    cout << "Enter date (day month year): ";
    while (!(cin >> d.day >> d.month >> d.year)) {
        clearInput();
        cout << "Invalid date. Enter day month year: ";
    }
    clearInput();
    return d;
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
        "Check Out Book",
        "Return Book",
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
            cout << CYAN << BOLD << "=== ADD BOOK ===\n\n" << RST;
            string isbn, title, author;
            int year, g;
            cout << "ISBN: ";       getline(cin, isbn);
            cout << "Title: ";      getline(cin, title);
            cout << "Author: ";     getline(cin, author);
            cout << "Copyright year: ";
            while (!(cin >> year)) { clearInput(); cout << "Enter a valid year: "; }
            cout << "Genre (0=Fiction, 1=Nonfiction, 2=Periodical, 3=Biography, 4=Children): ";
            while (!(cin >> g) || g < 0 || g > 4) { clearInput(); cout << "Enter 0-4: "; }
            clearInput();
            lib.addBook(Book(isbn, title, author, year, (Genre)g));
            cout << GREEN << "Book added.\n" << RST;
            pauseKey();
        } else if (choice == 3) {
            cout << CYAN << BOLD << "=== ADD PATRON ===\n\n" << RST;
            string name, card;
            int fees;
            cout << "Name: ";        getline(cin, name);
            cout << "Card number: "; getline(cin, card);
            cout << "Initial fees: ";
            while (!(cin >> fees)) { clearInput(); cout << "Enter a number: "; }
            clearInput();
            lib.addPatron(Patron(name, card, fees));
            cout << GREEN << "Patron added.\n" << RST;
            pauseKey();
        } else if (choice == 4) {
            cout << CYAN << BOLD << "=== CHECK OUT BOOK ===\n\n" << RST;
            string isbn, card;
            cout << "Book ISBN: ";   getline(cin, isbn);
            cout << "Patron card: "; getline(cin, card);
            Date d = readDate();
            lib.checkOut(Book(isbn, "", "", 0, fiction), Patron("", card), d);
            pauseKey();
        } else if (choice == 5) {
            cout << CYAN << BOLD << "=== RETURN BOOK ===\n\n" << RST;
            string isbn, card;
            cout << "Book ISBN: ";   getline(cin, isbn);
            cout << "Patron card: "; getline(cin, card);
            Date d = readDate();
            lib.checkIn(Book(isbn, "", "", 0, fiction), Patron("", card), d);
            pauseKey();
        } else if (choice == 6) {
            cout << CYAN << BOLD << "=== UPDATE PATRON FEES ===\n\n" << RST;
            string card;
            int fees;
            cout << "Patron card: "; getline(cin, card);
            cout << "New fees: ";
            while (!(cin >> fees)) { clearInput(); cout << "Enter a number: "; }
            clearInput();
            if (lib.setPatronFees(card, fees))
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
