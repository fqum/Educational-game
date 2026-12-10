#ifndef TEACHER_H
#define TEACHER_H

#include "DataStore.h"

#include <string>

class Teacher {
public:
    Teacher(const std::string& teacherName, const DataStore& store);

    Exercise createExercise() const;
    void viewStudentReports() const;

    const std::string& getName() const;

private:
    std::string name;
    const DataStore& dataStore;
};

#endif
