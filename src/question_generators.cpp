#include "learn_by_game/question_generators.hpp"

#include <array>
#include <string>

namespace learn_by_game {

MathQuestionGenerator::MathQuestionGenerator(unsigned int seed) : engine_(seed) {}

Exercise MathQuestionGenerator::addition() {
    const int first = std::uniform_int_distribution<int>(1, 20)(engine_);
    const int second = std::uniform_int_distribution<int>(1, 20)(engine_);
    return {"Mathematics - Addition",
            std::to_string(first) + " + " + std::to_string(second) + " = ?",
            std::to_string(first + second)};
}

Exercise MathQuestionGenerator::subtraction() {
    const int first = std::uniform_int_distribution<int>(10, 30)(engine_);
    const int second = std::uniform_int_distribution<int>(1, first)(engine_);
    return {"Mathematics - Subtraction",
            std::to_string(first) + " - " + std::to_string(second) + " = ?",
            std::to_string(first - second)};
}

LetterQuestionGenerator::LetterQuestionGenerator(unsigned int seed) : engine_(seed) {}

Exercise LetterQuestionGenerator::nextLetter() {
    const char letter = static_cast<char>(
        std::uniform_int_distribution<int>('A', 'Y')(engine_));
    return {"English Letters",
            std::string("What comes after the letter ") + letter + "?",
            std::string(1, static_cast<char>(letter + 1))};
}

NumberQuestionGenerator::NumberQuestionGenerator(unsigned int seed) : engine_(seed) {}

Exercise NumberQuestionGenerator::numberWordToDigit() {
    static const std::array<const char*, 10> names = {
        "Zero", "One", "Two", "Three", "Four",
        "Five", "Six", "Seven", "Eight", "Nine"
    };
    const int number = std::uniform_int_distribution<int>(0, 9)(engine_);
    return {"Numbers", std::string("Write the digit for: ") + names[static_cast<std::size_t>(number)],
            std::to_string(number)};
}

} // namespace learn_by_game
