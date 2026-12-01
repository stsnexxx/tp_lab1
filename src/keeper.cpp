#include "keeper.h"
#include "io.h"
#include "novelist.h"
#include "poet.h"
#include "scifi.h"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <utility>

static Base* make(const std::string& type) {
    if (type == Poet::kType) return new Poet;
    if (type == Novelist::kType) return new Novelist;
    if (type == SciFi::kType) return new SciFi;
    throw std::runtime_error("неизвестный тип записи '" + type + "'");
}

Keeper::Keeper() {
    std::cout << "[Keeper] конструктор по умолчанию\n";
}

// Делегирование к Keeper() нужно, чтобы при исключении посреди чтения
// сработал деструктор и освободил уже загруженные объекты.
Keeper::Keeper(const std::string& path) : Keeper() {
    std::cout << "[Keeper] конструктор с параметрами: " << path << '\n';
    std::ifstream in(path);
    if (!in) throw std::runtime_error("Не удалось открыть файл для чтения: " + path);
    // Только здесь известны файл и номер записи, поэтому контекст ошибки добавляется тут.
    int record = 0;
    try {
        for (std::string type; std::getline(in, type);) {
            ++record;
            *this += make(trim(type));
            items[count - 1]->load(in);
        }
    } catch (const std::exception& e) {
        throw std::runtime_error("Файл " + path + " повреждён, запись " + std::to_string(record) + ": " + e.what());
    }
}

Keeper::Keeper(const Keeper& other) : Keeper() {
    std::cout << "[Keeper] конструктор копирования\n";
    for (int i = 0; i < other.count; ++i) *this += other.items[i]->clone();
}

Keeper& Keeper::operator=(Keeper other) {
    std::swap(items, other.items);
    std::swap(count, other.count);
    return *this;
}

Keeper::~Keeper() {
    std::cout << "[Keeper] деструктор, удаляется записей: " << count << '\n';
    for (int i = 0; i < count; ++i) delete items[i];
    delete[] items;
}

int Keeper::size() const { return count; }

void Keeper::check(int i) const {
    if (count == 0) throw std::out_of_range("Контейнер пуст, сначала добавьте автора");
    if (i < 0 || i >= count) throw std::out_of_range("Нет записи с номером " + std::to_string(i + 1));
}

Base& Keeper::operator[](int i) {
    check(i);
    return *items[i];
}

const Base& Keeper::operator[](int i) const {
    check(i);
    return *items[i];
}

Keeper& Keeper::operator+=(Base* item) {
    auto** grown = new Base*[count + 1];
    std::copy_n(items, count, grown);
    grown[count++] = item;
    delete[] items;
    items = grown;
    return *this;
}

void Keeper::remove(int i) {
    check(i);
    delete items[i];
    std::copy(items + i + 1, items + count, items + i);
    --count;
}

void Keeper::save(const std::string& path) const {
    std::ofstream out(path);
    if (!out) throw std::runtime_error("Не удалось открыть файл для записи: " + path);
    for (int i = 0; i < count; ++i) {
        out << items[i]->type() << '\n';
        items[i]->save(out);
    }
    out.close();
    if (!out) throw std::runtime_error("Не удалось завершить запись в файл: " + path);
}

// Сначала читаем во временный объект: при ошибке в файле текущие данные не теряются.
void Keeper::load(const std::string& path) {
    *this = Keeper(path);
}

std::ostream& operator<<(std::ostream& out, const Keeper& keeper) {
    if (keeper.size() == 0) return out << "Контейнер пуст\n";
    for (int i = 0; i < keeper.size(); ++i) out << i + 1 << ". " << keeper[i] << '\n';
    return out;
}
