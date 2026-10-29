#include "io.h"
#include "keeper.h"
#include "novelist.h"
#include "poet.h"
#include "scifi.h"
#include <csignal>
#include <iostream>
#include <signal.h>
#include <stdexcept>

static volatile std::sig_atomic_t interrupted = 0;

static Base* create() {
    switch (readInt("Тип: 1 — поэт, 2 — романист, 3 — фантаст: ")) {
        case 1: return Poet::read();
        case 2: return Novelist::read();
        case 3: return SciFi::read();
        default: throw std::out_of_range("Нет такого типа автора");
    }
}

int main() {
    // Ctrl+C не убивает процесс сразу, а лишь прерывает ожидание ввода: программа выходит из меню
    // обычным путём, и деструкторы освобождают память. Без SA_RESTART getline не перезапускается.
    struct sigaction sa = {};
    sa.sa_handler = [](int) { interrupted = 1; };
    sigaction(SIGINT, &sa, nullptr);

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
