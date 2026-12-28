#include "subj.h"
#include <iostream>
#include <limits>
#include <string>
#include <windows.h>

namespace {
	// Игнорировать лишние символы в строке ввода до '\n'
    void ClearCin() {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    bool ReadInt(int& val) {
        if (std::cin >> val) {
            ClearCin();
            return true;
        }
        std::cin.clear();
        ClearCin();
        return false;
    }

    bool ReadDouble(double& val) {
        if (std::cin >> val) {
            ClearCin();
            return true;
        }
        std::cin.clear();
        ClearCin();
        return false;
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    SubjList catalog;
    int choice = -1;

    while (true) {
        std::cout << "\n--- Каталог звезд и планет ---\n"
                  << "1. Добавить звезду\n"
                  << "2. Добавить планету\n"
                  << "3. Вывести все тела\n"
                  << "4. Вывести тела одного типа\n"
                  << "5. Поиск по наименованию\n"
                  << "6. Поиск по удалению от Земли (интервал)\n"
                  << "7. Сортировать звезды (и планеты систем по орбите)\n"
                  << "8. Удалить элемент по индексу\n"
                  << "9. Очистить список\n"
                  << "0. Выход\n"
                  << "> ";

        if (!ReadInt(choice)) {
            std::cout << "Некорректный ввод.\n";
            continue;
        }

        if (choice == 0) {
            break;
        }

        switch (choice) {
            case 1: {
                Base* s = Base::Create(btStar);
                if (s) {
                        s->Input();
                    catalog.Add(s);
                    std::cout << "Звезда добавлена.\n";
                }
                break;
            }
            
            case 2: {
                Base* p = Base::Create(btPlanet);
                if (p) {
                    p->Input();
                    catalog.Add(p);
                    std::cout << "Планета добавлена.\n";
                }
                break;
            }
            
            case 3:
                catalog.PrintAll();
                break;
                
            case 4: {
                std::cout << "Тип (1 - звезда, 2 - планета): ";
                int t = 0;
                if (ReadInt(t) && (t == btStar || t == btPlanet)) {
                    catalog.PrintByType((BodyType)t);
                } else {
                    std::cout << "Неверный тип.\n";
                }
                break;
            }
            
            case 5: {
                std::string target;
                std::cout << "Введите наименование: ";
                std::getline(std::cin, target);
                catalog.FindByName(target);
                break;
            }
            
            case 6: {
                double minD = 0.0, maxD = 0.0;
                std::cout << "Нижняя граница расстояния: ";
                if (!ReadDouble(minD)) {
                    std::cout << "Ошибка ввода.\n";
                    break;
                }
                std::cout << "Верхняя граница расстояния: ";
                if (!ReadDouble(maxD)) {
                    std::cout << "Ошибка ввода.\n";
                    break;
                }
                catalog.FindByDistanceRange(minD, maxD);
                break;
            }
            
            case 7:
                catalog.SortStarsWithPlanets();
                break;
                
            case 8: {
                int idx = -1;
                std::cout << "Индекс элемента для удаления: ";
                if (ReadInt(idx)) {
                    if (idx < 0 || idx >= catalog.Count()) {
                        std::cout << "Неверный индекс.\n";
                        break;
                    }
                    catalog.Delete(idx);
                    std::cout << "Операция удаления выполнена.\n";
                } else {
                    std::cout << "Ошибка ввода индекса.\n";
                }
                break;
            }
            
            case 9:
                catalog.Clear();
                std::cout << "Список очищен.\n";
                break;
                
            default:
                std::cout << "Неверная команда.\n";
                break;
        }
    }
    std::cout << "Программа завершена.\n";
    return 0;
}