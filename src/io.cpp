#include "io.h"
#include <charconv>
#include <iostream>
#include <stdexcept>

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) throw std::runtime_error("Ввод с клавиатуры завершён");
    line = trim(line);
    if (line.empty()) throw std::invalid_argument("Значение не может быть пустым");
    return line;
}

int readInt(const std::string& prompt) {
    return toInt(readLine(prompt));
}

bool readBool(const std::string& prompt) {
    return toBool(readLine(prompt + " (1 — да, 0 — нет): "));
}

int toInt(const std::string& s) {
    int v = 0;
    auto [end, ec] = std::from_chars(s.data(), s.data() + s.size(), v);
    if (ec != std::errc{} || end != s.data() + s.size())
        throw std::invalid_argument("Ожидалось целое число, получено: '" + s + "'");
    return v;
}

bool toBool(const std::string& s) {
    if (s != "0" && s != "1") throw std::invalid_argument("Ожидалось 1 или 0, получено: '" + s + "'");
    return s == "1";
}

std::string readField(std::istream& in) {
    std::string line;
    if (!std::getline(in, line)) throw std::runtime_error("неожиданный конец данных");
    // Файл, сохранённый в Windows, на Linux и macOS читается с '\r' в конце каждой строки.
    return trim(line);
}

std::string trim(std::string_view s) {
    auto from = s.find_first_not_of(" \t\r");
    return from == s.npos ? "" : std::string(s.substr(from, s.find_last_not_of(" \t\r") - from + 1));
}
