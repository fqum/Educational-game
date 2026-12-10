#ifndef TEACHER_H
#define TEACHER_H
#include "DataStore.h"
#include "Shared.h"
#include <iostream>

class Teacher {
public:
    explicit Teacher(const std::string& teacherName) : name(teacherName) {}
    Exercise createNewExercise() const {
        Exercise e;
        std::cout << "\n--- Create an Exercise ---\n";
        e.type = readLine("Subject: ");
        e.question = readLine("Question: ");
        e.answer = readLine("Correct answer: ");
        return e;
    }
    void viewStudentReports() const {
        const std::vector<DataStore::ScoreRecord> rows = DataStore::loadScores();
        if (rows.empty()) { std::cout << "No student reports yet.\n"; return; }
        std::cout << "\nStudent\t\tScore\n------------------------------\n";
        for (std::vector<DataStore::ScoreRecord>::const_iterator it = rows.begin(); it != rows.end(); ++it)
            std::cout << it->name << "\t\t" << it->score << "\n";
    }
    std::string name;
};
#endif
