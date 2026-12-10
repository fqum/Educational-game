#ifndef STUDENT_H
#define STUDENT_H
#include "DataStore.h"
#include "Shared.h"
#include <iostream>

class Student {
public:
    explicit Student(const std::string& studentName)
        : name(studentName), score(DataStore::latestScoreFor(studentName)) {}
    void practice(const Exercise& exercise) {
        std::cout << "\n--- " << exercise.type << " ---\n" << exercise.question << "\n";
        const std::string answer = readLine("Your answer: ");
        if (exercise.checkAnswer(answer)) { std::cout << "Correct! +10 points.\n"; score += 10; }
        else std::cout << "Not quite. Correct answer: " << exercise.answer << "\n";
        std::cout << "Current score: " << score << "\n";
    }
    void saveMyScore() const {
        std::cout << (DataStore::saveScore(name, score) ? "Score saved.\n" : "Could not save score.\n");
    }
    std::string name;
    int score;
};
#endif
