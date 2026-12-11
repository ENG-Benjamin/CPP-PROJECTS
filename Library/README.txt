LIBRARY MANAGEMENT SYSTEM
=========================

FILES
-----
- Library.h       : Class declarations (Book, Patron, Transaction, Library, Date, Genre, Activity)
- Book.cpp        : Book constructors, getters, checkout/checkin, and << operator
- Patron.cpp      : Patron constructors, getters, and fee helpers
- Transaction.cpp : Transaction record class
- Library.cpp     : Library operations (add, checkout, checkin, fee updates, listings)
- main.cpp        : Interactive console menu with sample starter data
- Makefile        : Build automation rules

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
