#ifndef LIBRARY_H
#define LIBRARY_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

enum Genre { fiction, nonfiction, periodical, biography, children };

class Book {
    string isbn, title, author;
    int copyright;
    bool checkedOut;
    Genre genre;

public:
    Book();
    Book(string i, string t, string a, int c, Genre g);

    string getIsbn() const;
    string getTitle() const;
    string getAuthor() const;
    int getCopyright() const;
    bool isCheckedOut() const;
    Genre getGenre() const;

    void checkOut();
    void checkIn();

    bool operator==(const Book& b) const;
    bool operator!=(const Book& b) const;
    friend ostream& operator<<(ostream& out, const Book& b);
};

class Patron {
    string name, cardNumber;
    int fees;

public:
    Patron();
    Patron(string n, string card, int f = 0);

    string getName() const;
    string getCardNumber() const;
    int getFees() const;

    bool owesFees() const;
    void setFees(int f);
};

enum Activity { borrowed, returned };

struct Date {
    int day, month, year;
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

class Library {
    vector<Book> books;
    vector<Patron> patrons;
    vector<Transaction> transactions;

    int findBook(const string& isbn) const;
    int findPatron(const string& cardNumber) const;

public:
    void addBook(Book b);
    void addPatron(Patron p);
    void checkOut(Book b, Patron p, Date d);
    void checkIn(Book b, Patron p, Date d);
    bool setPatronFees(const string& cardNumber, int fees);

    vector<string> patronsWithFees() const;
    void listBooks() const;
    void listPatrons() const;
    void listTransactions() const;
};

#endif
