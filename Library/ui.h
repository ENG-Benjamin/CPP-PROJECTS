#ifndef UI_H
#define UI_H

#include "Library.h"
#include <string>
#include <vector>

// Displays an arrow-navigated colored menu and returns the selected index (or -1 on quit)
int showMenu(const string& title, const vector<string>& items);

// Displays a multi-select checklist (Space to toggle, Enter to confirm, Back option at bottom)
// Returns selected indices, or empty vector if Back/Quit is chosen.
vector<int> selectMultiple(const string& title, const vector<string>& items);

// Displays only book titles in a colored border; pressing Enter drops down book details
void browseBooks(const Library& lib);

// Waits for Enter/Space/Q before returning to the menu
void pauseKey();

#endif // UI_H
