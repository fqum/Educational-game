#include "learn_by_game/teacher.hpp"

#include "learn_by_game/input.hpp"

#include <iostream>
#include <utility>

namespace learn_by_game {

Teacher::Teacher(std::string teacherName, const DataStore& dataStore)
    : name_(std::move(teacherName)), dataStore_(dataStore) {}

const std::string& Teacher::name() const noexcept { return name_; }

Exercise Teacher::createExercise() const {
    std::cout << "\n--- Create a New Exercise ---\n";
    Exercise exercise;
    exercise.subject = readRequiredLine("Subject: ");
    exercise.question = readRequiredLine("Question: ");
    exercise.answer = readRequiredLine("Correct answer: ");
    return exercise;
}

void Teacher::showStudentReports() const {
    const std::vector<ScoreRecord> records = dataStore_.loadLatestScores();
    if (records.empty()) {
        std::cout << "No student reports are available yet.\n";
        return;
    }

    std::cout << "\n--- Latest Student Reports ---\n";
    std::cout << "Student\t\tLatest score\n";
    std::cout << "--------------------------------\n";
    for (const ScoreRecord& record : records) {
        std::cout << record.studentName << "\t\t" << record.score << '\n';
    }
}

} // namespace learn_by_game
