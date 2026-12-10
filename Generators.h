#ifndef GENERATORS_H
#define GENERATORS_H
#include "Shared.h"
#include <random>
#include <string>

class MathGenerator {
public:
    Exercise getPlusQuestion() const {
        const int a = number(1, 20), b = number(1, 20);
        return {"Mathematics - Addition", std::to_string(a) + " + " + std::to_string(b) + " = ?", std::to_string(a + b)};
    }
    Exercise getMinusQuestion() const {
        const int a = number(10, 30), b = number(1, a);
        return {"Mathematics - Subtraction", std::to_string(a) + " - " + std::to_string(b) + " = ?", std::to_string(a - b)};
    }
private:
    static int number(int low, int high) {
        static std::mt19937 engine(std::random_device{}());
        return std::uniform_int_distribution<int>(low, high)(engine);
    }
};

class LetterGenerator {
public:
    Exercise getQuestion() const {
        static std::mt19937 engine(std::random_device{}());
        const char letter = static_cast<char>(std::uniform_int_distribution<int>('A', 'Y')(engine));
        return {"English Letters", std::string("What comes after the letter ") + letter + "?", std::string(1, static_cast<char>(letter + 1))};
    }
};

class NumberGenerator {
public:
    Exercise getQuestion() const {
        static const std::string names[] = {"Zero","One","Two","Three","Four","Five","Six","Seven","Eight","Nine"};
        static std::mt19937 engine(std::random_device{}());
        const int n = std::uniform_int_distribution<int>(0, 9)(engine);
        return {"Numbers", "Write the digit for: " + names[n], std::to_string(n)};
    }
};
#endif
