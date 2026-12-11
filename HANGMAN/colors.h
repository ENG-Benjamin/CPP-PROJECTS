#ifndef COLORS_H
#define COLORS_H

#include <chrono>
#include <iostream>
#include <string>
#include <thread>

// ---------- ANSI styling ----------
inline const std::string BOLD     = "\033[1m";
inline const std::string DIM      = "\033[2m";
inline const std::string RST      = "\033[0m";
inline const std::string RED      = "\033[31m";
inline const std::string GREEN    = "\033[32m";
inline const std::string YELLOW   = "\033[33m";
inline const std::string CYAN     = "\033[36m";
inline const std::string BG_GREEN = "\033[42m\033[30m";
inline const std::string BG_RED   = "\033[41m\033[37m";

// ---------- Terminal utilities ----------
inline void cls()           { std::cout << "\033[2J\033[1;1H"; }
inline void hideCursor()    { std::cout << "\033[?25l" << std::flush; }
inline void showCursor()    { std::cout << "\033[?25h" << std::flush; }
inline void sleepMs(int ms) { std::this_thread::sleep_for(std::chrono::milliseconds(ms)); }

#endif // COLORS_H
