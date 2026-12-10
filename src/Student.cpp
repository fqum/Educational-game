#include "Student.h"

#include "Input.h"

#include <iostream>

Student::Student(const std::string& studentName, const DataStore& store)
    : name(studentName), score(0), dataStore(store) {
    dataStore.findLatestScore(name, score);
}

void Student::practice(const Exercise& exercise) {
    std::cout << "\n--- " << exercise.type << " ---\n";
    std::cout << exercise.question << '\n';

    const std::string answer = readLine("Your answer: ");

    if (exercise.checkAnswer(answer)) {
        score += 10;
        std::cout << "Correct! You earned 10 points.\n";
    } else {
        std::cout << "Not quite. The correct answer is: " << exercise.answer << '\n';
    }

    std::cout << "Current score: " << score << '\n';
}

bool Student::saveProgress() const {
    return dataStore.saveScore(name, score);
}

const std::string& Student::getName() const {
    return name;
}

int Student::getScore() const {
    return score;
}
