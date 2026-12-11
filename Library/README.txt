LIBRARY MANAGEMENT SYSTEM
=========================

FILES
-----
- Book.h / Book.cpp               : Book class, Genre enum, == / != / << operators
- Patron.h / Patron.cpp           : Patron class and fee tracking
- Transaction.h / Transaction.cpp : Transaction class, Activity enum, Date struct
- Library.h / Library.cpp         : Library class (books, patrons, transactions)
- colors.h                        : ANSI terminal color definitions
- input.h / input.cpp             : Cross-platform arrow-key, Space, Enter & Q/Esc input
- ui.h / ui.cpp                   : Colored menu, multi-select checklist, & book dropdown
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
- Up / Down Arrows    : Move through menu / list items
- Left / Right Arrows : Switch between [ PREVIOUS ] and [ QUIT ] buttons at the bottom
- Space               : Toggle checkboxes in multi-select (Check Out / Return)
- Enter               : Select menu item / confirm / toggle book details dropdown
- Q / Esc             : Quit
- Text Prompts        : Type 'back' at any prompt to cancel and return to the menu
- Date Format         : DD MM YYYY (e.g. 11 12 2026)
