#include "Transaction.h"

Transaction::Transaction(Book b, Patron p, Activity a, Date d) {
    book = b;
    patron = p;
    activity = a;
    date = d;
}

Book Transaction::getBook() const { return book; }
Patron Transaction::getPatron() const { return patron; }
Activity Transaction::getActivity() const { return activity; }
Date Transaction::getDate() const { return date; }
