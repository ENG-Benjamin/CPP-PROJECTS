#include "Library.h"

Book::Book() : copyright(0), checkedOut(false), genre(fiction) {}

Book::Book(string i, string t, string a, int c, Genre g)
    : isbn(i), title(t), author(a), copyright(c), checkedOut(false), genre(g) {}

string Book::getIsbn() const { return isbn; }
string Book::getTitle() const { return title; }
string Book::getAuthor() const { return author; }
int Book::getCopyright() const { return copyright; }
bool Book::isCheckedOut() const { return checkedOut; }
Genre Book::getGenre() const { return genre; }

void Book::checkOut() { checkedOut = true; }
void Book::checkIn() { checkedOut = false; }

bool Book::operator==(const Book& b) const { return isbn == b.isbn; }
bool Book::operator!=(const Book& b) const { return isbn != b.isbn; }

ostream& operator<<(ostream& out, const Book& b) {
    string names[] = {"Fiction", "Nonfiction", "Periodical", "Biography", "Children"};
    out << b.title << " by " << b.author
        << " | ISBN: " << b.isbn
        << " | " << b.copyright
        << " | " << names[b.genre]
        << " | " << (b.checkedOut ? "Checked Out" : "Available");
    return out;
}
