#include "Teacher.h"

#include "Input.h"

#include <iostream>

Teacher::Teacher(const std::string& teacherName, const DataStore& store)
    : name(teacherName), dataStore(store) {}

Exercise Teacher::createExercise() const {
    Exercise exercise;

    std::cout << "\n--- Create a New Exercise ---\n";
    exercise.type = readLine("Subject: ");
    exercise.question = readLine("Question: ");
    exercise.answer = readLine("Correct answer: ");

    return exercise;
}

void Teacher::viewStudentReports() const {
    const std::vector<ScoreRecord> records = dataStore.loadLatestScores();

    if (records.empty()) {
        std::cout << "No student reports are available yet.\n";
        return;
    }

    std::cout << "\n--- Student Reports ---\n";
    std::cout << "Student\t\tScore\n";
    std::cout << "------------------------------\n";

    for (const ScoreRecord& record : records) {
        std::cout << record.name << "\t\t" << record.score << '\n';
    }
}

const std::string& Teacher::getName() const {
    return name;
}
