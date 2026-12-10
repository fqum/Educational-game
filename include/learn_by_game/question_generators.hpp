#pragma once

#include "learn_by_game/exercise.hpp"

#include <random>

namespace learn_by_game {

class MathQuestionGenerator {
public:
    explicit MathQuestionGenerator(unsigned int seed = std::random_device{}());

    [[nodiscard]] Exercise addition() ;
    [[nodiscard]] Exercise subtraction();

private:
    std::mt19937 engine_;
};

class LetterQuestionGenerator {
public:
    explicit LetterQuestionGenerator(unsigned int seed = std::random_device{}());
    [[nodiscard]] Exercise nextLetter();

private:
    std::mt19937 engine_;
};

class NumberQuestionGenerator {
public:
    explicit NumberQuestionGenerator(unsigned int seed = std::random_device{}());
    [[nodiscard]] Exercise numberWordToDigit();

private:
    std::mt19937 engine_;
};

} // namespace learn_by_game
