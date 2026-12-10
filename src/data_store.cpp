#include "learn_by_game/data_store.hpp"

#include <cctype>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <system_error>
#include <utility>

namespace learn_by_game {
namespace {

std::string normalizedName(const std::string& name) {
    std::string result;
    result.reserve(name.size());
    for (const unsigned char character : name) {
        if (character != ' ' && character != '\t' && character != '\r' && character != '\n') {
            result.push_back(static_cast<char>(std::tolower(character)));
        }
    }
    return result;
}

} // namespace

DataStore::DataStore(std::filesystem::path dataDirectory)
    : dataDirectory_(std::move(dataDirectory)),
      scoresFile_(dataDirectory_ / "student_scores.txt"),
      exercisesFile_(dataDirectory_ / "teacher_exercises.txt") {
    std::error_code error;
    std::filesystem::create_directories(dataDirectory_, error);
}

std::vector<ScoreRecord> DataStore::loadScoreHistory() const {
    std::vector<ScoreRecord> records;
    std::ifstream file(scoresFile_);
    std::string line;

    while (std::getline(file, line)) {
        std::istringstream row(line);
        ScoreRecord record;
        if (!(row >> std::quoted(record.studentName) >> record.score)) continue;
        if (record.studentName.empty() || record.score < 0) continue;
        records.push_back(record);
    }
    return records;
}

std::vector<ScoreRecord> DataStore::loadLatestScores() const {
    std::vector<ScoreRecord> latest;
    for (const ScoreRecord& record : loadScoreHistory()) {
        const std::string key = normalizedName(record.studentName);
        bool updated = false;
        for (ScoreRecord& existing : latest) {
            if (normalizedName(existing.studentName) == key) {
                existing.score = record.score;
                updated = true;
                break;
            }
        }
        if (!updated) latest.push_back(record);
    }
    return latest;
}

int DataStore::latestScoreFor(const std::string& studentName) const {
    const std::string key = normalizedName(studentName);
    for (const ScoreRecord& record : loadLatestScores()) {
        if (normalizedName(record.studentName) == key) return record.score;
    }
    return 0;
}

bool DataStore::saveScore(const std::string& studentName, int score) const {
    if (studentName.empty() || score < 0) return false;
    std::ofstream file(scoresFile_, std::ios::app);
    if (!file) return false;
    file << std::quoted(studentName) << ' ' << score << '\n';
    return static_cast<bool>(file);
}

std::vector<Exercise> DataStore::loadExercises() const {
    std::vector<Exercise> exercises;
    std::ifstream file(exercisesFile_);
    std::string line;

    while (std::getline(file, line)) {
        std::istringstream row(line);
        Exercise exercise;
        if (!(row >> std::quoted(exercise.subject)
                  >> std::quoted(exercise.question)
                  >> std::quoted(exercise.answer))) continue;
        if (exercise.subject.empty() || exercise.question.empty() || exercise.answer.empty()) continue;
        exercises.push_back(exercise);
    }
    return exercises;
}

bool DataStore::saveExercise(const Exercise& exercise) const {
    if (exercise.subject.empty() || exercise.question.empty() || exercise.answer.empty()) return false;
    std::ofstream file(exercisesFile_, std::ios::app);
    if (!file) return false;
    file << std::quoted(exercise.subject) << ' '
         << std::quoted(exercise.question) << ' '
         << std::quoted(exercise.answer) << '\n';
    return static_cast<bool>(file);
}

const std::filesystem::path& DataStore::directory() const noexcept {
    return dataDirectory_;
}

} // namespace learn_by_game
