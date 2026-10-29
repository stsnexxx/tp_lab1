#pragma once
#include "base.h"
#include <iosfwd>
#include <string>

// Контейнер авторов: владеет объектами, хранит их в динамическом массиве указателей.
class Keeper {
public:
    Keeper();
    explicit Keeper(const std::string& path);  // восстановление из файла
    Keeper(const Keeper& other);
    Keeper& operator=(Keeper other);
    ~Keeper();

    int size() const;
    Base& operator[](int i);
    const Base& operator[](int i) const;
    Keeper& operator+=(Base* item);  // забирает владение item
    void remove(int i);
    void save(const std::string& path) const;
    void load(const std::string& path);

private:
    void check(int i) const;

    Base** items = nullptr;
    int count = 0;
};

std::ostream& operator<<(std::ostream& out, const Keeper& keeper);
