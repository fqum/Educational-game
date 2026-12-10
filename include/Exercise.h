#ifndef EXERCISE_H
#define EXERCISE_H

#include <cctype>
#include <string>

class Exercise {
public:
    std::string type;
    std::string question;
    std::string answer;

    bool checkAnswer(const std::string& input) const {
        if (input.size() != answer.size()) {
            return false;
        }

        for (std::size_t i = 0; i < input.size(); ++i) {
            if (std::tolower(static_cast<unsigned char>(input[i])) !=
                std::tolower(static_cast<unsigned char>(answer[i]))) {
                return false;
            }
        }

        return true;
    }
};

#endif
