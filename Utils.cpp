#include "Utils.h"
#include <limits>

namespace Utils {

    void clearScreen() {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
    }

    void printHeader(const std::string& title) {
        clearScreen();
        std::cout << "================================================\n";
        std::cout << " " << title << "\n";
        std::cout << "================================================\n\n";
    }

    void printDivider() {
        std::cout << "------------------------------------------------\n";
    }

    void waitForEnter() {
        std::cout << "\nPress Enter to continue...";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cin.get();
    }

}
