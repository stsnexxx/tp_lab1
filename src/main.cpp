#include "io.h"
#include "keeper.h"
#include "novelist.h"
#include "poet.h"
#include "scifi.h"
#include <csignal>
#include <iostream>
#include <stdexcept>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <signal.h>
#endif

static volatile std::sig_atomic_t interrupted = 0;

static void onInterrupt(int) { interrupted = 1; }

// Ctrl+C не убивает процесс сразу, а лишь прерывает ожидание ввода: программа выходит из меню
// обычным путём, и деструкторы освобождают память.
static void setupConsole() {
#ifdef _WIN32
    // Строки в исходниках в UTF-8, а консоль Windows по умолчанию в CP866 — без этого вместо кириллицы мусор.
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    // В Windows чтение из консоли по Ctrl+C прерывается само, достаточно обычного обработчика.
    std::signal(SIGINT, onInterrupt);
#else
    // std::signal в macOS ставит SA_RESTART, и getline продолжил бы ждать ввода; sigaction без этого флага — нет.
    struct sigaction sa = {};
    sa.sa_handler = onInterrupt;
    sigaction(SIGINT, &sa, nullptr);
#endif
}

static Base* create() {
    switch (readInt("Тип: 1 — поэт, 2 — романист, 3 — фантаст: ")) {
        case 1: return Poet::read();
        case 2: return Novelist::read();
        case 3: return SciFi::read();
        default: throw std::out_of_range("Нет такого типа автора");
    }
}

int main() {
    setupConsole();
    Keeper keeper;
    while (!interrupted) {
        std::cout << "\n=== Печатное издание (записей: " << keeper.size() << ") ===\n"
                     "1 — добавить автора\n"
                     "2 — удалить автора\n"
                     "3 — показать всех\n"
                     "4 — изменить автора\n"
                     "5 — дублировать автора\n"
                     "6 — сохранить в файл\n"
                     "7 — загрузить из файла\n"
                     "0 — выход\n";
        try {
            switch (readInt("> ")) {
                case 1: keeper += create(); break;
                case 2: keeper.remove(readInt("Номер записи: ") - 1); break;
                case 3: std::cout << keeper; break;
                case 4: keeper[readInt("Номер записи: ") - 1].edit(); break;
                case 5: keeper += keeper[readInt("Номер записи: ") - 1].clone(); break;
                case 6: keeper.save(readLine("Имя файла: ")); std::cout << "Сохранено\n"; break;
                case 7: keeper.load(readLine("Имя файла: ")); std::cout << "Загружено\n"; break;
                case 0: return 0;
                default: throw std::out_of_range("Нет такого пункта меню");
            }
        } catch (const std::exception& e) {
            if (interrupted || !std::cin) break;  // Ctrl+C или закрытый ввод (Ctrl+D)
            std::cout << "Ошибка: " << e.what() << '\n';
        }
    }
    std::cout << (interrupted ? "\nПрерывание (Ctrl+C), выход\n" : "\nВвод завершён, выход\n");
}
