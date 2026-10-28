#pragma once
#include <iosfwd>
#include <string>

// Абстрактный автор печатного издания. ФИО и список произведений есть у всех трёх
// наследников, поэтому хранятся здесь.
class Base {
public:
    Base();
    Base(const std::string& fio, const std::string& works);
    Base(const Base& other);
    // Копирование идёт только через clone(); присваивание через Base& срезало бы наследника.
    Base& operator=(const Base&) = delete;
    virtual ~Base();

    const std::string& getFio() const;
    void setFio(const std::string& fio);
    std::string getWorks() const;            // в виде "А; Б; В"
    void setWorks(const std::string& list);  // из строки "А; Б; В"

    virtual const char* type() const = 0;    // он же метка записи в файле
    virtual Base* clone() const = 0;
    virtual void edit() = 0;
    virtual void print(std::ostream& out) const;
    virtual void save(std::ostream& out) const;
    virtual void load(std::istream& in);

protected:
    static std::string readFio();
    static std::string readWorks();
    void editCommon(int field);  // поля 1 и 2, общие для всех наследников

private:
    std::string fio;
    std::string* works = nullptr;
    int workCount = 0;
};

std::ostream& operator<<(std::ostream& out, const Base& item);
