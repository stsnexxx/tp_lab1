#include "poet.h"
#include "io.h"
#include "years.h"
#include <iostream>

Poet::Poet() {
    std::cout << "[Поэт] конструктор по умолчанию\n";
}

Poet::Poet(const std::string& fio, const std::string& works, int born, int died) : Base(fio, works) {
    setYears(born, died);
    std::cout << "[Поэт] конструктор с параметрами: " << getFio() << '\n';
}

Poet::Poet(const Poet& other) : Base(other), born(other.born), died(other.died) {
    std::cout << "[Поэт] конструктор копирования: " << getFio() << '\n';
}

Poet::~Poet() {
    std::cout << "[Поэт] деструктор: " << getFio() << '\n';
}

int Poet::getBorn() const { return born; }
int Poet::getDied() const { return died; }

void Poet::setYears(int b, int d) {
    checkYears(b, d);
    born = b;
    died = d;
}

Poet* Poet::read() {
    auto fio = readFio();
    auto works = readWorks();
    int b, d;
    readYears(b, d);
    return new Poet(fio, works, b, d);
}

const char* Poet::type() const { return kType; }

Poet* Poet::clone() const { return new Poet(*this); }

void Poet::edit() {
    int field = readInt("Поле: 1 — ФИО, 2 — произведения, 3 — годы жизни: ");
    if (field != 3) return editCommon(field);
    int b, d;
    readYears(b, d);
    setYears(b, d);
}

void Poet::print(std::ostream& out) const {
    Base::print(out);
    out << "\n   Годы жизни: " << formatYears(born, died);
}

void Poet::save(std::ostream& out) const {
    Base::save(out);
    out << born << '\n' << died << '\n';
}

void Poet::load(std::istream& in) {
    Base::load(in);
    int b = toInt(readField(in));
    setYears(b, toInt(readField(in)));
}
