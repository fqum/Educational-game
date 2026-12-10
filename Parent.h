#ifndef PARENT_H
#define PARENT_H
#include "DataStore.h"
#include "Shared.h"
#include <cctype>
#include <iostream>

class Parent {
public:
    void checkMyChild() const {
        const std::string child = readLine("Enter your child's name: ");
        const std::vector<DataStore::ScoreRecord> rows = DataStore::loadScores();
        bool found = false;
        std::cout << "\n--- Progress Report: " << child << " ---\n";
        for (std::vector<DataStore::ScoreRecord>::const_iterator it = rows.begin(); it != rows.end(); ++it) {
            if (sameName(it->name, child)) {
                std::cout << "Saved score: " << it->score << "\n";
                found = true;
            }
        }
        if (!found) std::cout << "No saved results found for that name.\n";
    }
private:
    static bool sameName(const std::string& a, const std::string& b) {
        if (a.size() != b.size()) return false;
        for (std::size_t i = 0; i < a.size(); ++i)
            if (std::tolower(static_cast<unsigned char>(a[i])) != std::tolower(static_cast<unsigned char>(b[i]))) return false;
        return true;
    }
};
#endif
