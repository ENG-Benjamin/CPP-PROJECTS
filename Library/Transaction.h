#ifndef TRANSACTION_H
#define TRANSACTION_H

#include "Book.h"
#include "Patron.h"

enum Activity { borrowed, returned };

struct Date {
    int day;
    int month;
    int year;
};

class Transaction {
    Book book;
    Patron patron;
    Activity activity;
    Date date;

public:
    Transaction(Book b, Patron p, Activity a, Date d);

    Book getBook() const;
    Patron getPatron() const;
    Activity getActivity() const;
    Date getDate() const;
};

#endif
