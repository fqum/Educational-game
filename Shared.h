#ifndef SHARED_H
#define SHARED_H
#include <cctype>
#include <cstdlib>
#include <iostream>
#include <string>

struct Exercise {
    std::string type, question, answer;
    bool checkAnswer(const std::string& input) const {
        if (input.size() != answer.size()) return false;
        for (std::size_t i = 0; i < input.size(); ++i)
            if (std::tolower(static_cast<unsigned char>(input[i])) !=
                std::tolower(static_cast<unsigned char>(answer[i]))) return false;
        return true;
    }
};

inline std::string readLine(const std::string& prompt) {
    std::string value;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, value)) {
            std::cout << "\nInput closed. Exiting.\n";
            std::exit(0);
        }
        const std::size_t first = value.find_first_not_of(" \t\r\n");
        if (first != std::string::npos)
            return value.substr(first, value.find_last_not_of(" \t\r\n") - first + 1);
        std::cout << "Please enter a value.\n";
    }
}

inline int readChoice(const std::string& prompt, int minimum, int maximum) {
    while (true) {
        const std::string input = readLine(prompt);
        try {
            std::size_t used = 0;
            const int value = std::stoi(input, &used);
            if (used == input.size() && value >= minimum && value <= maximum) return value;
        } catch (const std::exception&) {}
        std::cout << "Choose a number from " << minimum << " to " << maximum << ".\n";
    }
}

inline void pauseForEnter() {
    std::cout << "\nPress Enter to continue...";
    std::string ignored;
    std::getline(std::cin, ignored);
}
#endif
