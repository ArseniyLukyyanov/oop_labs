#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "subj.h"

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    List list = {NULL, NULL};
    int cmd;
    Base* obj;
    char name[50];
    double min_d, max_d;

    while (1) {
        printf("\n1. Добавить\n2. Вывести список\n3. По типу\n4. Поиск по имени\n5. Звёзды по расстоянию\n6. Сортировка\n0. Выход\n> ");
        scanf("%d", &cmd);
        if (cmd == 0) break;

        switch (cmd) {
            case 1:
                printf("1-Звезда, 2-Планета: ");
                while (scanf("%d", &cmd) < 1 || cmd > 2){
					printf("Введите 1 или 2: ");
					while(getchar() != '\n');
				}
                obj = Create(cmd == 1 ? itStar : itPlanet);
                if (obj) {
                    Input(obj);
                    Add(&list, (Item*)obj);
                } else {
                    printf("Ошибка выделения памяти\n");
                }
                break;
            case 2: PrintList(&list); break;
            case 3:
                printf("1-Звезда, 2-Планета: ");
                scanf("%d", &cmd);
                PrintByType(&list, cmd == 1 ? itStar : itPlanet);
                break;
            case 4:
                printf("Название: ");
                scanf("%49s", name);
                obj = FindByName(&list, name);
                if (obj) Print(obj);
                else printf("Не найдено\n");
                break;
            case 5:
                printf("Мин и макс расстояние: ");
                scanf("%lf %lf", &min_d, &max_d);
                FindByDistance(&list, min_d, max_d);
                break;
            case 6:
                SortList(&list);
                printf("Отсортировано\n");
                break;
        }
    }
    Clear(&list);
    return 0;
}
