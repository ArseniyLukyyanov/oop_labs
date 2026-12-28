#include "list.h"
#include <iostream>
#include <limits>
#include <windows.h>

class DebugList : public List {
public:
    void Print() const {
        std::cout << "\n--- Состояние списка ---\n";
        if (!Head()) {
            std::cout << "  (пустой список)\n\n";
            return;
        }
        std::cout << " #\tадрес\t\tprev\t\tnext\n";
        int i = 0;
        for (Item* p = Head(); p; p = p->Next()) {
            std::cout << " " << i++ << "\t"
                      << p << "\t"
                      << p->Prev() << (p->Prev() ? "\t" : "\t\t")
                      << p->Next() << '\n';
        }
        std::cout << '\n';
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    DebugList L;
    int choice = -1;

    while (true) {
        L.Print();

        std::cout << "\n--- Меню ---\n"
                  << "1. Добавить элемент в конец\n"
                  << "2. Вставить элемент по индексу\n"
                  << "3. Извлечь элемент по индексу\n"
                  << "4. Удалить элемент по индексу\n"
                  << "5. Показать количество элементов\n"
                  << "6. Очистить список\n"
                  << "0. Выход\n"
                  << "> ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            choice = -1;
        }

        if (choice == 0) break;

        switch (choice) {
            case 1:
                L.Add(new Item());
                std::cout << "Элемент добавлен в список.\n";
                break;

            case 2: {
                int idx = 0;
                std::cout << "Индекс: ";
                std::cin >> idx;
                L.Insert(new Item(), idx);
                std::cout << "Элемент вставлен\n";
                break;
            }

            case 3: {
                int idx = 0;
                std::cout << "Индекс для извлечения: ";
                std::cin >> idx;
                if (idx < 0 || idx >= L.Count()) {
                    std::cout << "Неверный индекс.\n";
                    break;
                }
                Item* p = L.Remove(idx);
                std::cout << "Извлечён элемент с адресом: " << p << '\n';
                if (p) {
                    std::cout << "Удалить элемент навсегда? (1 — да): ";
                    int del = 0;
                    std::cin >> del;
                    if (del == 1) delete p;
                }
                break;
            }

            case 4: {
                int idx = 0;
                std::cout << "Индекс для удаления: ";
                std::cin >> idx;
                if (idx < 0 || idx >= L.Count()) {
                    std::cout << "Неверный индекс.\n";
                    break;
                }
                L.Delete(idx);
                std::cout << "Элемент удалён.\n";
                break;
            }

            case 5:
                std::cout << "Количество элементов: " << L.Count() << '\n';
                break;

            case 6:
                L.Clear();
                std::cout << "Список очищен.\n";
                break;

            default:
                std::cout << "Неверная команда.\n";
        }
    }
    std::cout << "Программа завершена.\n";
    return 0;
}