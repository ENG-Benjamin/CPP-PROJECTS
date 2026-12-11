#ifndef COLORS_H
#define COLORS_H

#include <iostream>
#include <string>

inline const std::string RST      = "\033[0m";
inline const std::string BOLD     = "\033[1m";
inline const std::string DIM      = "\033[2m";
inline const std::string RED      = "\033[1;31m";
inline const std::string GREEN    = "\033[1;32m";
inline const std::string YELLOW   = "\033[1;33m";
inline const std::string CYAN     = "\033[1;36m";
inline const std::string BG_CYAN  = "\033[46;30m";
inline const std::string BG_GREEN = "\033[42;30m";

inline void cls() {
    std::cout << "\033[2J\033[1;1H";
}

#endif // COLORS_H
