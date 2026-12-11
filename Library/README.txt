LIBRARY MANAGEMENT SYSTEM
=========================

FILES
-----
- Book.h / Book.cpp               : Book class, Genre enum, == / != / << operators
- Patron.h / Patron.cpp           : Patron class and fee tracking
- Transaction.h / Transaction.cpp : Transaction class, Activity enum, Date struct
- Library.h / Library.cpp         : Library class (books, patrons, transactions)
- colors.h                        : ANSI terminal color definitions
- input.h / input.cpp             : Cross-platform arrow-key & Enter/Space input
- ui.h / ui.cpp                   : Colored arrow-navigated menu & book dropdown list
- main.cpp                        : Application entry point with sample data
- Makefile                        : Build automation rules

HOW TO BUILD AND RUN
--------------------
1. Open a terminal in the Library directory:
   cd Library

2. Build the executable:
   Option A (using make):
     make

   Option B (using g++ directly):
     g++ -std=c++17 -Wall -Wextra -O2 main.cpp Library.cpp Book.cpp Patron.cpp Transaction.cpp input.cpp ui.cpp -o library

3. Run the program:
   ./library        (Linux / macOS)
   library.exe      (Windows)

4. Clean build files (optional):
   make clean

CONTROLS
--------
- Up / Down Arrows : Move selection
- Enter / Space    : Select menu item / toggle book details dropdown
- Q / Esc          : Back / Exit
