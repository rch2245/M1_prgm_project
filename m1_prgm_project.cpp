
#include "pch.h"
#include <iostream>
#include <limits>
#include "rock_paper_scissors.h"
#include "gradebook.h"

int main() {
    while (true) {
        std::cout << "\n==============================\n";
        std::cout << "  C++ M1 Project \n";
        std::cout << "==============================\n";
        std::cout << "1) Rock, Paper, Scissors\n";
        std::cout << "2) Grade Book\n";
        std::cout << "0) Exit\n";
        std::cout << "Select an option: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter 0, 1, or 2.\n";
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        switch (choice) {
        case 1:
            runRockPaperScissors();
            break;
        case 2:
            runGradeBook();
            break;
        case 0:
            std::cout << "Goodbye!\n";
            return 0;
        default:
            std::cout << "Invalid option. Please enter 0, 1, or 2.\n";
        }
    }
}
