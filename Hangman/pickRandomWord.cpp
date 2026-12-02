 #include<iostream>
 using namespace std;
 string pickRandomWord() {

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

    // Randomly select a category
    int categoryIndex = rand() % 5;

    // Display the selected category
    cout << "\nCategory: " << categories[categoryIndex] << endl;

    // Randomly select a word from that category
    int wordIndex = rand() % 5;

    switch(categoryIndex) {

        case 0: return technology[wordIndex];
        case 1: return animals[wordIndex];
        case 2: return countries[wordIndex];
        case 3: return food[wordIndex];
        case 4: return sports[wordIndex];
    }

    return "";
}



