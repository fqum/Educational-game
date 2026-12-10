#pragma once

#include <cstdlib>
#include <iostream>
#include <string>

namespace learn_by_game {

std::string readRequiredLine(const std::string& prompt);
int readInteger(const std::string& prompt, int minimum, int maximum);
void waitForEnter();

} // namespace learn_by_game
