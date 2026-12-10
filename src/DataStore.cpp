#include "DataStore.h"

#include <cctype>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace {
bool sameName(const std::string& first, const std::string& second) {
    if (first.size() != second.size()) {
        return false;
    }

    for (std::size_t i = 0; i < first.size(); ++i) {
        if (std::tolower(static_cast<unsigned char>(first[i])) !=
            std::tolower(static_cast<unsigned char>(second[i]))) {
            return false;
        }
    }

    return true;
}
}

std::vector<ScoreRecord> DataStore::loadScores() const {
    std::vector<ScoreRecord> records;
    std::ifstream file("school_data.txt");
    std::string line;

    while (std::getline(file, line)) {
        std::istringstream row(line);
        ScoreRecord record;

        if (row >> std::quoted(record.name) >> record.score) {
            records.push_back(record);
        }
    }

    return records;
}

std::vector<ScoreRecord> DataStore::loadLatestScores() const {
    std::vector<ScoreRecord> latest;
    const std::vector<ScoreRecord> records = loadScores();

    for (const ScoreRecord& record : records) {
        bool found = false;

        for (ScoreRecord& saved : latest) {
            if (sameName(saved.name, record.name)) {
                saved.score = record.score;
                found = true;
                break;
            }
        }

        if (!found) {
            latest.push_back(record);
        }
    }

    return latest;
}

bool DataStore::findLatestScore(const std::string& name, int& score) const {
    const std::vector<ScoreRecord> records = loadLatestScores();

    for (const ScoreRecord& record : records) {
        if (sameName(record.name, name)) {
            score = record.score;
            return true;
        }
    }

    return false;
}

bool DataStore::saveScore(const std::string& name, int score) const {
    if (name.empty() || score < 0) {
        return false;
    }

    std::ofstream file("school_data.txt", std::ios::app);
    if (!file) {
        return false;
    }

    file << std::quoted(name) << ' ' << score << '\n';
    return static_cast<bool>(file);
}

std::vector<Exercise> DataStore::loadExercises() const {
    std::vector<Exercise> exercises;
    std::ifstream file("teacher_exercises.txt");
    std::string line;

    while (std::getline(file, line)) {
        std::istringstream row(line);
        Exercise exercise;

        if (row >> std::quoted(exercise.type)
                >> std::quoted(exercise.question)
                >> std::quoted(exercise.answer)) {
            exercises.push_back(exercise);
        }
    }

    return exercises;
}

bool DataStore::saveExercise(const Exercise& exercise) const {
    if (exercise.type.empty() || exercise.question.empty() || exercise.answer.empty()) {
        return false;
    }

    std::ofstream file("teacher_exercises.txt", std::ios::app);
    if (!file) {
        return false;
    }

    file << std::quoted(exercise.type) << ' '
         << std::quoted(exercise.question) << ' '
         << std::quoted(exercise.answer) << '\n';

    return static_cast<bool>(file);
}
