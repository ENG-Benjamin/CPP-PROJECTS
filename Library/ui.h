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

#endif // UI_H
