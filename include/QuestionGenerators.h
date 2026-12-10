#ifndef QUESTION_GENERATORS_H
#define QUESTION_GENERATORS_H

#include "Exercise.h"

#include <random>

class MathGenerator {
public:
    MathGenerator();

    Exercise getAdditionQuestion();
    Exercise getSubtractionQuestion();

private:
    std::mt19937 randomEngine;
};

class LetterGenerator {
public:
    LetterGenerator();

    Exercise getQuestion();

private:
    std::mt19937 randomEngine;
};

class NumberGenerator {
public:
    NumberGenerator();

    Exercise getQuestion();

private:
    std::mt19937 randomEngine;
};

#endif
