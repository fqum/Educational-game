#include "learn_by_game/student.hpp"

#include "learn_by_game/input.hpp"

#include <iostream>
#include <utility>

namespace learn_by_game {

Student::Student(std::string studentName, const DataStore& dataStore)
    : name_(std::move(studentName)),
      score_(dataStore.latestScoreFor(name_)),
      dataStore_(dataStore) {}

const std::string& Student::name() const noexcept { return name_; }
int Student::score() const noexcept { return score_; }

void Student::practice(const Exercise& exercise) {
    std::cout << "\n--- " << exercise.subject << " ---\n"
              << exercise.question << '\n';
    const std::string answer = readRequiredLine("Your answer: ");

    if (exercise.checkAnswer(answer)) {
        score_ += 10;
        std::cout << "Correct! You earned 10 points.\n";
    } else {
        std::cout << "Not quite. The correct answer is: " << exercise.answer << '\n';
    }
    std::cout << "Current score: " << score_ << '\n';
}

bool Student::saveProgress() const {
    return dataStore_.saveScore(name_, score_);
}

} // namespace learn_by_game
