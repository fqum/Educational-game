#include "QuestionGenerators.h"

#include <string>

MathGenerator::MathGenerator() : randomEngine(std::random_device{}()) {}

Exercise MathGenerator::getAdditionQuestion() {
    const int first = std::uniform_int_distribution<int>(1, 20)(randomEngine);
    const int second = std::uniform_int_distribution<int>(1, 20)(randomEngine);

    Exercise exercise;
    exercise.type = "Mathematics - Addition";
    exercise.question = std::to_string(first) + " + " +
                        std::to_string(second) + " = ?";
    exercise.answer = std::to_string(first + second);
    return exercise;
}

Exercise MathGenerator::getSubtractionQuestion() {
    const int first = std::uniform_int_distribution<int>(10, 30)(randomEngine);
    const int second = std::uniform_int_distribution<int>(1, first)(randomEngine);

    Exercise exercise;
    exercise.type = "Mathematics - Subtraction";
    exercise.question = std::to_string(first) + " - " +
                        std::to_string(second) + " = ?";
    exercise.answer = std::to_string(first - second);
    return exercise;
}

LetterGenerator::LetterGenerator() : randomEngine(std::random_device{}()) {}

Exercise LetterGenerator::getQuestion() {
    const char letter = static_cast<char>(
        std::uniform_int_distribution<int>('A', 'Y')(randomEngine));

    Exercise exercise;
    exercise.type = "English Letters";
    exercise.question = std::string("What comes after the letter ") + letter + "?";
    exercise.answer = std::string(1, static_cast<char>(letter + 1));
    return exercise;
}

NumberGenerator::NumberGenerator() : randomEngine(std::random_device{}()) {}

Exercise NumberGenerator::getQuestion() {
    static const std::string names[] = {
        "Zero", "One", "Two", "Three", "Four",
        "Five", "Six", "Seven", "Eight", "Nine"
    };

    const int number = std::uniform_int_distribution<int>(0, 9)(randomEngine);

    Exercise exercise;
    exercise.type = "Numbers";
    exercise.question = "Write the digit for: " + names[number];
    exercise.answer = std::to_string(number);
    return exercise;
}
