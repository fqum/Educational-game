#ifndef INPUT_H
#define INPUT_H

#include <string>

std::string readLine(const std::string& prompt);
int readInteger(const std::string& prompt, int minimum, int maximum);
void pauseForEnter();

#endif
