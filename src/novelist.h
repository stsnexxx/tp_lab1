#pragma once
#include "base.h"

class Novelist : public Base {
public:
    static constexpr const char* kType = "Романист";

    Novelist();
    Novelist(const std::string& fio, const std::string& works, int born, int died, const std::string& bio);
    Novelist(const Novelist& other);
    ~Novelist() override;

    int getBorn() const;
    int getDied() const;
    void setYears(int born, int died);  // died == 0 — жив
    const std::string& getBio() const;
    void setBio(const std::string& bio);

    static Novelist* read();
    const char* type() const override;
    Novelist* clone() const override;
    void edit() override;
    void print(std::ostream& out) const override;
    void save(std::ostream& out) const override;
    void load(std::istream& in) override;

private:
    int born = 0;
    int died = 0;
    std::string bio;
};
