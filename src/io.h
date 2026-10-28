#pragma once
#include <iosfwd>
#include <string>
#include <string_view>

// Ввод с клавиатуры и чтение полей из файла; ошибки формата — через исключения.
std::string readLine(const std::string& prompt);  // без пробелов по краям, пустую строку не принимает
int readInt(const std::string& prompt);
bool readBool(const std::string& prompt);
int toInt(const std::string& s);
bool toBool(const std::string& s);
std::string readField(std::istream& in);
std::string trim(std::string_view s);
