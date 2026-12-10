#include "learn_by_game/input.hpp"

#include <exception>
#include <iostream>
#include <limits>
#include <string>

namespace learn_by_game {

namespace {
std::string trim(const std::string& value) {
    const std::size_t first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return {};
    return value.substr(first, value.find_last_not_of(" \t\r\n") - first + 1);
}
} // namespace

std::string readRequiredLine(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string value;
        if (!std::getline(std::cin, value)) {
            std::cout << "\nInput stream closed. Exiting safely.\n";
            std::exit(0);
        }

        value = trim(value);
        if (!value.empty()) return value;
        std::cout << "This field cannot be empty. Please try again.\n";
    }
}

int readInteger(const std::string& prompt, int minimum, int maximum) {
    while (true) {
        const std::string value = readRequiredLine(prompt);
        try {
            std::size_t parsed = 0;
            const int number = std::stoi(value, &parsed);
            if (parsed == value.size() && number >= minimum && number <= maximum) {
                return number;
            }
        } catch (const std::exception&) {
            // The same validation message is used for invalid text and out-of-range values.
        }
        std::cout << "Please enter a whole number from " << minimum
                  << " to " << maximum << ".\n";
    }
}

void waitForEnter() {
    std::cout << "\nPress Enter to continue...";
    std::string ignored;
    if (!std::getline(std::cin, ignored)) std::exit(0);
}

} // namespace learn_by_game
