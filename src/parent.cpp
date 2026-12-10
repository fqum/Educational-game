#include "learn_by_game/parent.hpp"

#include "learn_by_game/input.hpp"

#include <cctype>
#include <iostream>

namespace learn_by_game {

Parent::Parent(const DataStore& dataStore) : dataStore_(dataStore) {}

void Parent::showChildProgress() const {
    const std::string childName = readRequiredLine("Enter your child's name: ");
    const std::string key = [&childName] {
        std::string value;
        for (const unsigned char character : childName) {
            if (character != ' ' && character != '\t') {
                value.push_back(static_cast<char>(std::tolower(character)));
            }
        }
        return value;
    }();

    bool found = false;
    for (const ScoreRecord& record : dataStore_.loadLatestScores()) {
        std::string candidate;
        for (const unsigned char character : record.studentName) {
            if (character != ' ' && character != '\t') {
                candidate.push_back(static_cast<char>(std::tolower(character)));
            }
        }
        if (candidate == key) {
            std::cout << "\n--- Progress Report ---\n"
                      << "Student: " << record.studentName << '\n'
                      << "Latest score: " << record.score << '\n';
            found = true;
            break;
        }
    }

    if (!found) std::cout << "No saved progress was found for that name.\n";
}

} // namespace learn_by_game
