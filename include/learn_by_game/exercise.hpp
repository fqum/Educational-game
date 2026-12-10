#pragma once

#include <cctype>
#include <string>

namespace learn_by_game {

struct Exercise {
    std::string subject;
    std::string question;
    std::string answer;

    [[nodiscard]] bool checkAnswer(const std::string& input) const {
        const auto trim = [](const std::string& value) {
            const std::size_t first = value.find_first_not_of(" \t\r\n");
            if (first == std::string::npos) return std::string{};
            return value.substr(first, value.find_last_not_of(" \t\r\n") - first + 1);
        };

        const std::string candidate = trim(input);
        const std::string expected = trim(answer);
        if (candidate.size() != expected.size()) return false;

        for (std::size_t i = 0; i < candidate.size(); ++i) {
            const auto left = static_cast<unsigned char>(candidate[i]);
            const auto right = static_cast<unsigned char>(expected[i]);
            if (std::tolower(left) != std::tolower(right)) return false;
        }
        return true;
    }
};

} // namespace learn_by_game
