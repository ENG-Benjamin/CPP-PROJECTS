LIBRARY MANAGEMENT SYSTEM
=========================

FILES
-----
- Book.h / Book.cpp               : Book class, Genre enum, == / != / << operators
- Patron.h / Patron.cpp           : Patron class and fee tracking
- Transaction.h / Transaction.cpp : Transaction class, Activity enum, Date struct
- Library.h / Library.cpp         : Library class (books, patrons, transactions)
- main.cpp                        : Simple console menu with sample data
- Makefile                        : Build automation rules

HOW TO BUILD AND RUN
--------------------
1. Open a terminal in the Library directory:
   cd Library

2. Build the executable:
   Option A (using make):
     make

   Option B (using g++ directly):
     g++ -std=c++17 -Wall -Wextra -O2 main.cpp Library.cpp Book.cpp Patron.cpp Transaction.cpp -o library

3. Run the program:
   ./library        (Linux / macOS)
   library.exe      (Windows)

4. Clean build files (optional):
   make clean
