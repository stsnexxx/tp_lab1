#pragma once
#include <string>

// Годы жизни есть у поэтов и романистов; died == 0 означает, что автор жив.
void checkYears(int born, int died);
void readYears(int& born, int& died);
std::string formatYears(int born, int died);
