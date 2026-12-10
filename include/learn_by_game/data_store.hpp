#pragma once

#include "learn_by_game/exercise.hpp"

#include <filesystem>
#include <string>
#include <vector>

namespace learn_by_game {

struct ScoreRecord {
    std::string studentName;
    int score{};
};

class DataStore {
public:
    explicit DataStore(std::filesystem::path dataDirectory = "data");

    [[nodiscard]] std::vector<ScoreRecord> loadScoreHistory() const;
    [[nodiscard]] std::vector<ScoreRecord> loadLatestScores() const;
    [[nodiscard]] int latestScoreFor(const std::string& studentName) const;
    bool saveScore(const std::string& studentName, int score) const;

    [[nodiscard]] std::vector<Exercise> loadExercises() const;
    bool saveExercise(const Exercise& exercise) const;

    [[nodiscard]] const std::filesystem::path& directory() const noexcept;

private:
    std::filesystem::path dataDirectory_;
    std::filesystem::path scoresFile_;
    std::filesystem::path exercisesFile_;
};

} // namespace learn_by_game
