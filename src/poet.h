#pragma once
#include "base.h"

class Poet : public Base {
public:
    static constexpr const char* kType = "Поэт";

    Poet();
    Poet(const std::string& fio, const std::string& works, int born, int died);
    Poet(const Poet& other);
    ~Poet() override;

    int getBorn() const;
    int getDied() const;
    void setYears(int born, int died);  // died == 0 — жив

    static Poet* read();
    const char* type() const override;
    Poet* clone() const override;
    void edit() override;
    void print(std::ostream& out) const override;
    void save(std::ostream& out) const override;
    void load(std::istream& in) override;

private:
    int born = 0;
    int died = 0;
};
