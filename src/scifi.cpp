#include "scifi.h"
#include "io.h"
#include <iostream>

static const char* kFilmedPrompt = "Сняты ли фильмы по книгам";

SciFi::SciFi() {
    std::cout << "[Фантаст] конструктор по умолчанию\n";
}

SciFi::SciFi(const std::string& fio, const std::string& works, bool filmed) : Base(fio, works), filmed(filmed) {
    std::cout << "[Фантаст] конструктор с параметрами: " << getFio() << '\n';
}

SciFi::SciFi(const SciFi& other) : Base(other), filmed(other.filmed) {
    std::cout << "[Фантаст] конструктор копирования: " << getFio() << '\n';
}

SciFi::~SciFi() {
    std::cout << "[Фантаст] деструктор: " << getFio() << '\n';
}

bool SciFi::getFilmed() const { return filmed; }
void SciFi::setFilmed(bool value) { filmed = value; }

SciFi* SciFi::read() {
    auto fio = readFio();
    auto works = readWorks();
    bool f = readBool(kFilmedPrompt);
    return new SciFi(fio, works, f);
}

const char* SciFi::type() const { return kType; }

SciFi* SciFi::clone() const { return new SciFi(*this); }

void SciFi::edit() {
    int field = readInt("Поле: 1 — ФИО, 2 — произведения, 3 — экранизации: ");
    if (field != 3) return editCommon(field);
    setFilmed(readBool(kFilmedPrompt));
}

void SciFi::print(std::ostream& out) const {
    Base::print(out);
    out << "\n   Экранизации: " << (filmed ? "есть" : "нет");
}

void SciFi::save(std::ostream& out) const {
    Base::save(out);
    out << filmed << '\n';
}

void SciFi::load(std::istream& in) {
    Base::load(in);
    setFilmed(toBool(readField(in)));
}
