#include "Library.h"

void Library::addBook(Book b) { books.push_back(b); }
void Library::addPatron(Patron p) { patrons.push_back(p); }

void Library::checkOut(Book b, Patron p, Date d) {
    int bookIndex = -1, patronIndex = -1;
    for (int i = 0; i < (int)books.size(); i++)
        if (books[i] == b) bookIndex = i;
    for (int i = 0; i < (int)patrons.size(); i++)
        if (patrons[i].getCardNumber() == p.getCardNumber()) patronIndex = i;

    if (bookIndex == -1 || patronIndex == -1) {
        cout << "Error: book or patron is not in the library\n";
        return;
    }
    if (patrons[patronIndex].owesFees()) {
        cout << "Error: " << p.getName() << " owes fees\n";
        return;
    }
    if (books[bookIndex].isCheckedOut()) {
        cout << "Error: " << b.getTitle() << " is already checked out\n";
        return;
    }

    books[bookIndex].checkOut();
    transactions.push_back(Transaction(b, p, borrowed, d));
    cout << p.getName() << " checked out " << b.getTitle() << "\n";
}

vector<string> Library::patronsWithFees() const {
    vector<string> names;
    for (Patron p : patrons)
        if (p.owesFees()) names.push_back(p.getName());
    return names;
}
