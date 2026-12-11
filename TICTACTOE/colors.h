#ifndef COLORS_H
#define COLORS_H

#include <string>

// ANSI terminal colors: text (FG) and highlight background (BG)
inline const std::string RST = "\033[0m";
inline const std::string DIM = "\033[2m";
inline const std::string BOLD = "\033[1m";

inline const std::string FG[] = {
    "\033[1;36m", "\033[1;31m", "\033[1;32m",
    "\033[1;33m", "\033[1;35m", "\033[1;34m"
};

inline const std::string BG[] = {
    "\033[46;30m", "\033[41;97m", "\033[42;30m",
    "\033[43;30m", "\033[45;97m", "\033[44;97m"
};

inline const std::string CNAME[] = {
    "Cyan", "Red", "Green", "Yellow", "Magenta", "Blue"
};

constexpr int NUM_COLORS = 6;

#endif // COLORS_H
