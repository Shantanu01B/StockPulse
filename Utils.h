#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <iostream>
#include <iomanip>

namespace Utils {
    // Console UI helpers
    void clearScreen();
    void printHeader(const std::string& title);
    void printDivider();
    void waitForEnter();
}

#endif // UTILS_H
