#pragma once

#include "learn_by_game/data_store.hpp"

#include <string>

namespace learn_by_game {

class Student {
public:
    Student(std::string studentName, const DataStore& dataStore);

    [[nodiscard]] const std::string& name() const noexcept;
    [[nodiscard]] int score() const noexcept;
    void practice(const Exercise& exercise);
    bool saveProgress() const;

private:
    std::string name_;
    int score_{};
    const DataStore& dataStore_;
};

} // namespace learn_by_game
