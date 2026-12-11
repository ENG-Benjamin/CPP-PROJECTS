#include <iostream>
#include <cstdlib>
#include "Hangman.h"
using namespace std;

WordEntry pickRandomWord() {
    string technology[] = {
        "motherboard", "powercontroller", "software", "internet", "processing unit"
    };

    string animals[] = {
        "elephant", "lion", "giraffe", "crocodile", "rabbit"
    };

    string countries[] = {
        "rwanda", "uganda", "kenya", "tanzania", "nigeria"
    };

    string food[] = {
        "banana", "potato", "chicken", "pineapple", "avocado"
    };

    string sports[] = {
        "football", "basketball", "volleyball", "swimming", "tennis"
    };

    string categories[] = {
        "Technology", "Animals", "Countries", "Food", "Sports"
    };

    int categoryIndex = rand() % 5;
    int wordIndex = rand() % 5;

    WordEntry entry;
    entry.category = categories[categoryIndex];

    switch (categoryIndex) {
        case 0: entry.word = technology[wordIndex]; break;
        case 1: entry.word = animals[wordIndex]; break;
        case 2: entry.word = countries[wordIndex]; break;
        case 3: entry.word = food[wordIndex]; break;
        case 4: entry.word = sports[wordIndex]; break;
    }

    return entry;
}
