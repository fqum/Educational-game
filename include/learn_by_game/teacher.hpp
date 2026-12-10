#pragma once

#include "learn_by_game/data_store.hpp"

#include <string>

namespace learn_by_game {

class Teacher {
public:
    Teacher(std::string teacherName, const DataStore& dataStore);

    [[nodiscard]] const std::string& name() const noexcept;
    [[nodiscard]] Exercise createExercise() const;
    void showStudentReports() const;

private:
    std::string name_;
    const DataStore& dataStore_;
};

} // namespace learn_by_game
