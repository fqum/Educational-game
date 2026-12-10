#ifndef DATA_STORE_H
#define DATA_STORE_H
#include "Shared.h"
#include <fstream>
#include <iomanip>
#include <vector>

namespace DataStore {
static const char* SCORE_FILE = "school_data.txt";
static const char* EXERCISE_FILE = "exercises.txt";
struct ScoreRecord { std::string name; int score; };

inline std::vector<ScoreRecord> loadScores() {
    std::vector<ScoreRecord> rows;
    std::ifstream file(SCORE_FILE);
    ScoreRecord row;
    while (file >> std::quoted(row.name) >> row.score) rows.push_back(row);
    return rows;
}
inline bool saveScore(const std::string& name, int score) {
    std::ofstream file(SCORE_FILE, std::ios::app);
    if (!file) return false;
    file << std::quoted(name) << ' ' << score << '\n';
    return static_cast<bool>(file);
}
inline int latestScoreFor(const std::string& name) {
    int score = 0;
    const std::vector<ScoreRecord> rows = loadScores();
    for (std::vector<ScoreRecord>::const_iterator it = rows.begin(); it != rows.end(); ++it)
        if (it->name == name) score = it->score;
    return score;
}
inline std::vector<Exercise> loadExercises() {
    std::vector<Exercise> rows;
    std::ifstream file(EXERCISE_FILE);
    Exercise row;
    while (file >> std::quoted(row.type) >> std::quoted(row.question) >> std::quoted(row.answer))
        rows.push_back(row);
    return rows;
}
inline bool saveExercise(const Exercise& exercise) {
    std::ofstream file(EXERCISE_FILE, std::ios::app);
    if (!file) return false;
    file << std::quoted(exercise.type) << ' ' << std::quoted(exercise.question) << ' '
         << std::quoted(exercise.answer) << '\n';
    return static_cast<bool>(file);
}
}
#endif
