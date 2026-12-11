#ifndef BOOK_H
#define BOOK_H

#include <iostream>
#include <string>
using namespace std;

enum Genre { fiction, nonfiction, periodical, biography, children };

class Book {
    string isbn;
    string title;
    string author;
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

#endif
