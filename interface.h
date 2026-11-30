#ifndef INTERFACE_H
#define INTERFACE_H

    using namespace std;

class Interface
{ 
public:

vvoid displayBoard(char board[3][3]) {
    cout << "   ┌───┬───┬───┐\n";
    for (int i = 0; i < 3; i++) {
        cout << "  "<< " │ " << board[i][0] << " │ " << board[i][1] << " │ " << board[i][2] << " │\n";
        if (i < 2) {
            cout << "   ├───┼───┼───┤\n";
        }
    }
    cout << "   └───┴───┴───┘\n\n";
}

};