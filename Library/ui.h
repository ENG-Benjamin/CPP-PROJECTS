#ifndef UI_H
#define UI_H

#include "Library.h"
#include <string>
#include <vector>

// Return codes for navigation
const int NAV_PREV = -1;
const int NAV_QUIT = -2;

// Displays an arrow-navigated colored menu.
// If showPrevQuit is true, bottom row has [ PREVIOUS ] and [ QUIT ] buttons.
// Returns selected index (0..n-1), NAV_PREV, or NAV_QUIT.
int showMenu(const string& title, const vector<string>& items, bool showPrevQuit = true);

// Displays a multi-select checklist (Space to toggle) with [ CONFIRM ], [ PREVIOUS ], [ QUIT ].
// Sets quitProgram = true if QUIT was chosen. Returns empty vector on PREVIOUS or QUIT.
vector<int> selectMultiple(const string& title, const vector<string>& items, bool& quitProgram);

// Displays only book titles in a colored border; Enter toggles details; bottom has [ PREVIOUS ] [ QUIT ].
// Returns false if QUIT was chosen, true if PREVIOUS was chosen.
bool browseBooks(const Library& lib);

// Shows [ PREVIOUS ]  [ QUIT ] buttons at the bottom of a screen.
// Returns true for PREVIOUS, false for QUIT.
bool pausePrevQuit();

// Interactive text input with [ PREVIOUS ] and [ QUIT ] buttons at the bottom.
// Press Down arrow anytime to jump to [ PREVIOUS ] / [ QUIT ].
// Returns true if submitted, false if cancelled (sets quitProgram=true on QUIT).
bool promptText(const string& title, const vector<string>& summaryLines,
                const string& label, string& out, bool& quitProgram,
                const string& hint = "");

// Interactive integer input with [ PREVIOUS ] and [ QUIT ] buttons at the bottom.
bool promptInt(const string& title, const vector<string>& summaryLines,
               const string& label, int& out, bool& quitProgram,
               const string& hint = "");

// Interactive date input (DD MM YYYY) with [ PREVIOUS ] and [ QUIT ] buttons at the bottom.
bool promptDate(const string& title, const vector<string>& summaryLines,
                Date& out, bool& quitProgram);

#endif // UI_H
