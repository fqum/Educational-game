#pragma once

#include "learn_by_game/data_store.hpp"

#include <string>

namespace learn_by_game {

class Parent {
public:
    explicit Parent(const DataStore& dataStore);

    void showChildProgress() const;

private:
    const DataStore& dataStore_;
};

} // namespace learn_by_game
