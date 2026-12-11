#include "Library.h"

int main() {
    Library lib;

    Book b1("111", "Things Fall Apart", "Chinua Achebe", 1958, fiction);
    Book b2("222", "Long Walk to Freedom", "Nelson Mandela", 1994, biography);
    Book b3("333", "The Gruffalo", "Julia Donaldson", 1999, children);

    Patron p1("Alice", "C001");
    Patron p2("Brian", "C002", 500);
    Patron p3("Claire", "C003");

    lib.addBook(b1);
    lib.addBook(b2);
    lib.addPatron(p1);
    lib.addPatron(p2);

    cout << b1 << endl;

    Date today = {3, 12, 2026};
    lib.checkOut(b1, p1, today);   // works
    lib.checkOut(b1, p1, today);   // already checked out
    lib.checkOut(b2, p2, today);   // Brian owes fees
    lib.checkOut(b3, p1, today);   // book not in library
    lib.checkOut(b2, p3, today);   // patron not in library

    cout << "\nPatrons who owe fees:\n";
    for (string name : lib.patronsWithFees())
        cout << name << endl;

    return 0;
}
