#ifndef STUDENT_H
#define STUDENT_H

#include "DataStore.h"

#include <string>

class Student {
public:
    Student(const std::string& studentName, const DataStore& store);

    void practice(const Exercise& exercise);
    bool saveProgress() const;

    const std::string& getName() const;
    int getScore() const;

private:
    std::string name;
    int score;
    const DataStore& dataStore;
};

#endif
