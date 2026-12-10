#include "Input.h"

#include <cstdlib>
#include <iostream>
#include <limits>
#include <stdexcept>

std::string readLine(const std::string& prompt) {
    while (true) {
        std::cout << prompt;

        std::string value;
        if (!std::getline(std::cin, value)) {
            std::cout << "\nInput ended. Goodbye.\n";
            std::exit(0);
        }

        const std::size_t first = value.find_first_not_of(" \t\r\n");
        if (first != std::string::npos) {
            const std::size_t last = value.find_last_not_of(" \t\r\n");
            return value.substr(first, last - first + 1);
        }

        std::cout << "Please enter a value.\n";
    }
}

int readInteger(const std::string& prompt, int minimum, int maximum) {
    while (true) {
        const std::string value = readLine(prompt);

        try {
            std::size_t position = 0;
            const int number = std::stoi(value, &position);

            if (position == value.size() && number >= minimum && number <= maximum) {
                return number;
            }
        } catch (const std::exception&) {
            // Ask again when the input is not a valid number.
        }

        std::cout << "Enter a number from " << minimum << " to " << maximum << ".\n";
    }
}

void pauseForEnter() {
    std::cout << "\nPress Enter to continue...";
    std::string ignored;
    if (!std::getline(std::cin, ignored)) {
        std::exit(0);
    }
}
