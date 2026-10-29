#pragma once
#include "base.h"

class SciFi : public Base {
public:
    static constexpr const char* kType = "Фантаст";

    SciFi();
    SciFi(const std::string& fio, const std::string& works, bool filmed);
    SciFi(const SciFi& other);
    ~SciFi() override;

    bool getFilmed() const;
    void setFilmed(bool filmed);

    static SciFi* read();
    const char* type() const override;
    SciFi* clone() const override;
    void edit() override;
    void print(std::ostream& out) const override;
    void save(std::ostream& out) const override;
    void load(std::istream& in) override;

private:
    bool filmed = false;  // сняты ли фильмы по книгам
};
