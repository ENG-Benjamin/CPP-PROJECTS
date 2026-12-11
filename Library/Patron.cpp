#include "Patron.h"

Patron::Patron() {
    fees = 0;
}

Patron::Patron(string n, string card, int f) {
    name = n;
    cardNumber = card;
    fees = f;
}

string Patron::getName() const { return name; }
string Patron::getCardNumber() const { return cardNumber; }
int Patron::getFees() const { return fees; }

bool Patron::owesFees() const { return fees > 0; }
void Patron::setFees(int f) { fees = f; }
