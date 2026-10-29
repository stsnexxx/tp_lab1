#include "base.h"
#include "io.h"
#include <algorithm>
#include <iostream>
#include <stdexcept>

Base::Base() : fio("Неизвестно") {
    std::cout << "[Base] конструктор по умолчанию\n";
}

Base::Base(const std::string& fio, const std::string& works) {
    setFio(fio);
    setWorks(works);
    std::cout << "[Base] конструктор с параметрами: " << getFio() << '\n';
}

Base::Base(const Base& other)
    : fio(other.fio), works(new std::string[other.workCount]), workCount(other.workCount) {
    std::copy_n(other.works, workCount, works);
    std::cout << "[Base] конструктор копирования: " << fio << '\n';
}

Base::~Base() {
    delete[] works;
    std::cout << "[Base] деструктор: " << fio << '\n';
}

const std::string& Base::getFio() const { return fio; }

void Base::setFio(const std::string& value) {
    auto trimmed = trim(value);
    if (trimmed.empty()) throw std::invalid_argument("ФИО не может быть пустым");
    fio = std::move(trimmed);
}

std::string Base::getWorks() const {
    std::string list;
    for (int i = 0; i < workCount; ++i) {
        if (i) list += "; ";
        list += works[i];
    }
    return list;
}

void Base::setWorks(const std::string& list) {
    auto* items = new std::string[std::count(list.begin(), list.end(), ';') + 1];
    int n = 0;
    for (std::string_view rest = list;;) {
        auto pos = rest.find(';');
        if (auto work = trim(rest.substr(0, pos)); !work.empty()) items[n++] = std::move(work);
        if (pos == rest.npos) break;
        rest.remove_prefix(pos + 1);
    }
    if (n == 0) {
        delete[] items;
        throw std::invalid_argument("Нужно указать хотя бы одно произведение");
    }
    delete[] works;
    works = items;
    workCount = n;
}

void Base::print(std::ostream& out) const {
    out << type() << "\n   ФИО: " << fio << "\n   Произведения (" << workCount << "): " << getWorks();
}

void Base::save(std::ostream& out) const {
    out << fio << '\n' << getWorks() << '\n';
}

void Base::load(std::istream& in) {
    setFio(readField(in));
    setWorks(readField(in));
}

std::string Base::readFio() { return readLine("ФИО: "); }
std::string Base::readWorks() { return readLine("Произведения через ';': "); }

void Base::editCommon(int field) {
    switch (field) {
        case 1: setFio(readFio()); break;
        case 2: setWorks(readWorks()); break;
        default: throw std::out_of_range("Нет поля с номером " + std::to_string(field));
    }
}

std::ostream& operator<<(std::ostream& out, const Base& item) {
    item.print(out);
    return out;
}
