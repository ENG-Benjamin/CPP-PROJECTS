#include "Library.h"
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

    int choice = -1;
    while (choice != 0) {
        cout << "\n=== LIBRARY MENU ===\n"
             << "1. List books\n"
             << "2. List patrons\n"
             << "3. Add book\n"
             << "4. Add patron\n"
             << "5. Check out book\n"
             << "6. Return book\n"
             << "7. Update patron fees\n"
             << "8. Patrons who owe fees\n"
             << "9. Transaction history\n"
             << "0. Exit\n"
             << "Choice: ";

        if (!(cin >> choice)) {
            clearInput();
            cout << "Please enter a number.\n";
            choice = -1;
            continue;
        }
        clearInput();

        if (choice == 1) {
            lib.listBooks();
        } else if (choice == 2) {
            lib.listPatrons();
        } else if (choice == 3) {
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
            lib.addBook(Book(isbn, title, author, year, static_cast<Genre>(g)));
        } else if (choice == 4) {
            string name, card;
            int fees;
            cout << "Name: ";        getline(cin, name);
            cout << "Card number: "; getline(cin, card);
            cout << "Initial fees: ";
            while (!(cin >> fees)) { clearInput(); cout << "Enter a number: "; }
            clearInput();
            lib.addPatron(Patron(name, card, fees));
        } else if (choice == 5) {
            string isbn, card;
            cout << "Book ISBN: ";   getline(cin, isbn);
            cout << "Patron card: "; getline(cin, card);
            Date d = readDate();
            lib.checkOut(Book(isbn, "", "", 0, fiction), Patron("", card), d);
        } else if (choice == 6) {
            string isbn, card;
            cout << "Book ISBN: ";   getline(cin, isbn);
            cout << "Patron card: "; getline(cin, card);
            Date d = readDate();
            lib.checkIn(Book(isbn, "", "", 0, fiction), Patron("", card), d);
        } else if (choice == 7) {
            string card;
            int fees;
            cout << "Patron card: "; getline(cin, card);
            cout << "New fees: ";
            while (!(cin >> fees)) { clearInput(); cout << "Enter a number: "; }
            clearInput();
            if (lib.setPatronFees(card, fees))
                cout << "Fees updated.\n";
            else
                cout << "Patron not found.\n";
        } else if (choice == 8) {
            vector<string> owed = lib.patronsWithFees();
            if (owed.empty()) {
                cout << "No patrons owe fees.\n";
            } else {
                cout << "Patrons who owe fees:\n";
                for (const string& name : owed) cout << "- " << name << "\n";
            }
        } else if (choice == 9) {
            lib.listTransactions();
        } else if (choice != 0) {
            cout << "Invalid choice.\n";
        }
    }

    cout << "Goodbye!\n";
    return 0;
}
