#include "novelist.h"
#include "io.h"
#include "years.h"
#include <iostream>
#include <stdexcept>

Novelist::Novelist() {
    std::cout << "[Романист] конструктор по умолчанию\n";
}

Novelist::Novelist(const std::string& fio, const std::string& works, int born, int died, const std::string& bio)
    : Base(fio, works) {
    setYears(born, died);
    setBio(bio);
    std::cout << "[Романист] конструктор с параметрами: " << getFio() << '\n';
}

Novelist::Novelist(const Novelist& other) : Base(other), born(other.born), died(other.died), bio(other.bio) {
    std::cout << "[Романист] конструктор копирования: " << getFio() << '\n';
}

Novelist::~Novelist() {
    std::cout << "[Романист] деструктор: " << getFio() << '\n';
}

int Novelist::getBorn() const { return born; }
int Novelist::getDied() const { return died; }

void Novelist::setYears(int b, int d) {
    checkYears(b, d);
    born = b;
    died = d;
}

const std::string& Novelist::getBio() const { return bio; }
void Novelist::setBio(const std::string& value) {
    auto trimmed = trim(value);
    if (trimmed.empty()) throw std::invalid_argument("Биография не может быть пустой");
    bio = std::move(trimmed);
}

Novelist* Novelist::read() {
    auto fio = readFio();
    auto works = readWorks();
    int b, d;
    readYears(b, d);
    auto bio = readLine("Краткая биография: ");
    return new Novelist(fio, works, b, d, bio);
}

const char* Novelist::type() const { return kType; }

Novelist* Novelist::clone() const { return new Novelist(*this); }

void Novelist::edit() {
    int field = readInt("Поле: 1 — ФИО, 2 — произведения, 3 — годы жизни, 4 — биография: ");
    if (field == 4) return setBio(readLine("Краткая биография: "));
    if (field != 3) return editCommon(field);
    int b, d;
    readYears(b, d);
    setYears(b, d);
}

void Novelist::print(std::ostream& out) const {
    Base::print(out);
    out << "\n   Годы жизни: " << formatYears(born, died) << "\n   Биография: " << bio;
}

void Novelist::save(std::ostream& out) const {
    Base::save(out);
    out << born << '\n' << died << '\n' << bio << '\n';
}

void Novelist::load(std::istream& in) {
    Base::load(in);
    int b = toInt(readField(in));
    setYears(b, toInt(readField(in)));
    setBio(readField(in));
}
