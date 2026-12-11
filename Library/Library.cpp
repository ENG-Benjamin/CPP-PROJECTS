#include "Library.h"

int Library::findBook(const string& isbn) const {
    for (int i = 0; i < (int)books.size(); i++) {
        if (books[i].getIsbn() == isbn) return i;
    }
    return -1;
}

int Library::findPatron(const string& cardNumber) const {
    for (int i = 0; i < (int)patrons.size(); i++) {
        if (patrons[i].getCardNumber() == cardNumber) return i;
    }
    return -1;
}

void Library::addBook(Book b) {
    if (findBook(b.getIsbn()) != -1) {
        cout << "Error: book with ISBN " << b.getIsbn() << " already exists\n";
        return;
    }
    books.push_back(b);
}

void Library::addPatron(Patron p) {
    if (findPatron(p.getCardNumber()) != -1) {
        cout << "Error: patron with card " << p.getCardNumber() << " already exists\n";
        return;
    }
    patrons.push_back(p);
}

void Library::checkOut(Book b, Patron p, Date d) {
    int bookIndex = findBook(b.getIsbn());
    int patronIndex = findPatron(p.getCardNumber());

    if (bookIndex == -1 || patronIndex == -1) {
        cout << "Error: book or patron is not in the library\n";
        return;
    }
    if (patrons[patronIndex].owesFees()) {
        cout << "Error: " << patrons[patronIndex].getName() << " owes fees\n";
        return;
    }
    if (books[bookIndex].isCheckedOut()) {
        cout << "Error: " << books[bookIndex].getTitle() << " is already checked out\n";
        return;
    }

    books[bookIndex].checkOut();
    transactions.push_back(Transaction(books[bookIndex], patrons[patronIndex], borrowed, d));
    cout << patrons[patronIndex].getName() << " checked out " << books[bookIndex].getTitle() << "\n";
}

void Library::checkIn(Book b, Patron p, Date d) {
    int bookIndex = findBook(b.getIsbn());
    int patronIndex = findPatron(p.getCardNumber());

    if (bookIndex == -1 || patronIndex == -1) {
        cout << "Error: book or patron is not in the library\n";
        return;
    }
    if (!books[bookIndex].isCheckedOut()) {
        cout << "Error: " << books[bookIndex].getTitle() << " is not checked out\n";
        return;
    }

    books[bookIndex].checkIn();
    transactions.push_back(Transaction(books[bookIndex], patrons[patronIndex], returned, d));
    cout << patrons[patronIndex].getName() << " returned " << books[bookIndex].getTitle() << "\n";
}

bool Library::setPatronFees(const string& cardNumber, int fees) {
    int patronIndex = findPatron(cardNumber);
    if (patronIndex == -1) return false;
    patrons[patronIndex].setFees(fees);
    return true;
}

vector<string> Library::patronsWithFees() const {
    vector<string> names;
    for (const Patron& p : patrons) {
        if (p.owesFees()) names.push_back(p.getName());
    }
    return names;
}

void Library::listBooks() const {
    if (books.empty()) {
        cout << "No books in library.\n";
        return;
    }
    for (const Book& b : books) {
        cout << "- " << b << "\n";
    }
}

void Library::listPatrons() const {
    if (patrons.empty()) {
        cout << "No patrons in library.\n";
        return;
    }
    for (const Patron& p : patrons) {
        cout << "- " << p.getName()
             << " (Card: " << p.getCardNumber()
             << ", Fees: " << p.getFees() << ")\n";
    }
}

void Library::listTransactions() const {
    if (transactions.empty()) {
        cout << "No transactions yet.\n";
        return;
    }
    for (const Transaction& t : transactions) {
        Date d = t.getDate();
        cout << "- [" << d.day << "/" << d.month << "/" << d.year << "] "
             << t.getPatron().getName() << " "
             << (t.getActivity() == borrowed ? "borrowed" : "returned") << " "
             << t.getBook().getTitle() << "\n";
    }
}
