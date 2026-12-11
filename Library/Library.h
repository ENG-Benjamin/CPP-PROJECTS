#ifndef LIBRARY_H
#define LIBRARY_H

#include "Book.h"
#include "Patron.h"
#include "Transaction.h"
#include <vector>

class Library {
    vector<Book> books;
    vector<Patron> patrons;
    vector<Transaction> transactions;

    int findBook(string isbn) const;
    int findPatron(string cardNumber) const;

public:
    void addBook(Book b);
    void addPatron(Patron p);
    void checkOut(Book b, Patron p, Date d);
    void checkIn(Book b, Patron p, Date d);
    bool setPatronFees(string cardNumber, int fees);

    vector<string> patronsWithFees() const;
    const vector<Book>& getBooks() const;
    const vector<Patron>& getPatrons() const;
    void listBooks() const;
    void listPatrons() const;
    void listTransactions() const;
};

#endif
