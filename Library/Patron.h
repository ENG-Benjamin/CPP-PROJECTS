#ifndef PATRON_H
#define PATRON_H

#include <string>
using namespace std;

class Patron {
    string name;
    string cardNumber;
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

#endif
