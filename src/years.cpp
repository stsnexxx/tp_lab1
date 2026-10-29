#include "years.h"
#include "io.h"
#include <stdexcept>

void checkYears(int born, int died) {
    if (born <= 0) throw std::invalid_argument("Год рождения должен быть положительным");
    if (died != 0 && died < born) throw std::invalid_argument("Год смерти не может быть раньше года рождения");
}

void readYears(int& born, int& died) {
    born = readInt("Год рождения: ");
    died = readInt("Год смерти (0 — жив): ");
}

std::string formatYears(int born, int died) {
    return std::to_string(born) + " — " + (died ? std::to_string(died) : "н. в.");
}
