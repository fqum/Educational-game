#ifndef DATA_STORE_H
#define DATA_STORE_H

#include "Exercise.h"

#include <string>
#include <vector>

struct ScoreRecord {
    std::string name;
    int score;
};

class DataStore {
public:
    std::vector<ScoreRecord> loadScores() const;
    std::vector<ScoreRecord> loadLatestScores() const;
    bool findLatestScore(const std::string& name, int& score) const;
    bool saveScore(const std::string& name, int score) const;

    std::vector<Exercise> loadExercises() const;
    bool saveExercise(const Exercise& exercise) const;
};

#endif
