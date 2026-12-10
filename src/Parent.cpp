#include "Parent.h"

#include "Input.h"

#include <iostream>

Parent::Parent(const DataStore& store) : dataStore(store) {}

void Parent::checkChildProgress() const {
    const std::string childName = readLine("Enter your child's name: ");

    int score = 0;
    if (dataStore.findLatestScore(childName, score)) {
        std::cout << "\n--- Child Progress Report ---\n";
        std::cout << "Student: " << childName << '\n';
        std::cout << "Latest score: " << score << '\n';
    } else {
        std::cout << "No saved progress was found for that name.\n";
    }
}
