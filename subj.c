#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "subj.h"

typedef struct {
    struct Item* prev;
    struct Item* next;
    ItemType type;
    char name[50];
    double mass;
    double diameter;
    double temperature;
    double magnitude;
    double distance;
} Star;

typedef struct {
    struct Item* prev;
    struct Item* next;
    ItemType type;
    char name[50];
    double mass;
    double diameter;
    char parent_star[50];
    double orbit_diam;
} Planet;

static void InputStar(Star* s)
{
    printf("Название звезды: ");
    scanf("%50s", s->name);

    printf("Масса (массы Солнца): ");
    while (scanf("%lf", &s->mass) != 1) {
        printf("Ошибка! Введите число: ");
        while (getchar() != '\n');
    }

    printf("Диаметр (км): ");
    while (scanf("%lf", &s->diameter) != 1) {
        printf("Ошибка! Введите число: ");
        while (getchar() != '\n');
    }

    printf("Температура (K): ");
    while (scanf("%lf", &s->temperature) != 1) {
        printf("Ошибка! Введите число: ");
        while (getchar() != '\n');
    }

    printf("Видимая величина: ");
    while (scanf("%lf", &s->magnitude) != 1) {
        printf("Ошибка! Введите число: ");
        while (getchar() != '\n');
    }

    printf("Расстояние (св. лет): ");
    while (scanf("%lf", &s->distance) != 1) {
        printf("Ошибка! Введите число: ");
        while (getchar() != '\n');
    }
}

static void InputPlanet(Planet* p)
{
    printf("Название планеты: ");
    scanf("%50s", p->name);

    printf("Масса (массы Земли): ");
    while (scanf("%lf", &p->mass) != 1) {
        printf("Ошибка! Введите число: ");
        while (getchar() != '\n');
    }

    printf("Диаметр (км): ");
    while (scanf("%lf", &p->diameter) != 1) {
        printf("Ошибка! Введите число: ");
        while (getchar() != '\n');
    }

    printf("Звезда-родитель: ");
    scanf("%s", p->parent_star);

    printf("Диаметр орбиты (а.е.): ");
    while (scanf("%lf", &p->orbit_diam) != 1) {
        printf("Ошибка! Введите число: ");
        while (getchar() != '\n');
    }
}

void PrintStar(const Star* s)
{
    printf("Звезда: %s\n", s->name);
    printf("  Масса (массы Солнца): %f\n", s->mass);
    printf("  Диаметр (км): %f\n", s->diameter);
    printf("  Температура (K): %f\n", s->temperature);
    printf("  Видимая величина: %f\n", s->magnitude);
    printf("  Расстояние (св. лет): %f\n", s->distance);
}

void PrintPlanet(const Planet* p)
{
    printf("Планета: %s\n", p->name);
    printf("  Масса (массы Земли): %f\n", p->mass);
    printf("  Диаметр (км): %f\n", p->diameter);
    printf("  Звезда: %s\n", p->parent_star);
    printf("  Орбита (а.е.): %f\n", p->orbit_diam);
}

void Input(Base* obj)
{
    if (!obj) return;
    switch (obj->type) {
        case itStar:   InputStar((Star*)obj);   break;
        case itPlanet: InputPlanet((Planet*)obj); break;
        default:       printf("Ошибка: неизвестный тип объекта\n"); break;
    }
}

void Print(const Base* obj)
{
    if (!obj) {
        printf("Ошибка ввода\n");
        return;
    }
    switch (obj->type) {
        case itStar:   PrintStar((Star*)obj);   break;
        case itPlanet: PrintPlanet((Planet*)obj); break;
        default:       printf("Неизвестный тип объекта!\n"); break;
    }
}

Base* Create(ItemType t)
{
    Base* p = NULL;
    if (t == itStar) {
        p = (Base*)malloc(sizeof(Star));
    } else if (t == itPlanet) {
        p = (Base*)malloc(sizeof(Planet));
    }
    if (p) {
        p->type = t;
        p->prev = p->next = NULL;
        p->name[0] = '\0';
        p->mass = p->diameter = 0.0;
    }
    return p;
}

void PrintList(const List* list)
{
    Item* p = list ? list->head : NULL;
    if (!p) {
        printf("Список пуст.\n");
        return;
    }
    while (p) {
        Print((Base*)p);
        printf("\n");
        p = p->next;
    }
}

void PrintByType(const List* list, ItemType t)
{
    Item* p = list ? list->head : NULL;
    int found = 0;
    while (p) {
        Base* b = (Base*)p;
        if (b->type == t) {
            Print(b);
            printf("\n");
            found = 1;
        }
        p = p->next;
    }
    if (!found) printf("Нет объектов этого типа.\n");
}

Base* FindByName(const List* list, const char* name)
{
    Item* p = list ? list->head : NULL;
    while (p) {
        Base* b = (Base*)p;
        if (strcmp(b->name, name) == 0) return b;
        p = p->next;
    }
    return NULL;
}

void FindByDistance(const List* list, double min_d, double max_d)
{
    Item* p = list ? list->head : NULL;
    int found = 0;
    while (p) {
        Base* b = (Base*)p;
        if (b->type == itStar) {
            Star* s = (Star*)b;
            if (s->distance >= min_d && s->distance <= max_d) {
                Print(b);
                printf("\n");
                found = 1;
            }
        }
        p = p->next;
    }
    if (!found) printf("Звёзд в этом диапазоне нет.\n");
}

int CompareItems(const void* a, const void* b) {
    Base* obj1 = *(Base**)a;
    Base* obj2 = *(Base**)b;

    char sys1[50], sys2[50];

    if (obj1->type == itStar) {
        strcpy(sys1, obj1->name);
    } else {
        strcpy(sys1, ((Planet*)obj1)->parent_star);
    }

    if (obj2->type == itStar) {
        strcpy(sys2, obj2->name);
    } else {
        strcpy(sys2, ((Planet*)obj2)->parent_star);
    }

    int res = strcmp(sys1, sys2);
    if (res != 0) return res;

    if (obj1->type != obj2->type) {
        return (obj1->type - obj2->type);
    }

    if (obj1->type == itPlanet) {
        double d1 = ((Planet*)obj1)->orbit_diam;
        double d2 = ((Planet*)obj2)->orbit_diam;
        if (d1 < d2) return -1;
        if (d1 > d2) return 1;
    }
    return 0;
}

void SortList(List* list) {
    if (!list || !list->head) return;

    int n = Count(list);
    if (n < 2) return; 

    Base** arr = (Base**)malloc(n * sizeof(Base*));
    if (!arr) return;

    Item* p = list->head;
    for (int i = 0; i < n; i++) {
        arr[i] = (Base*)p;
        p = p->next;
    }

    qsort(arr, n, sizeof(Base*), CompareItems);

    list->head = (Item*)arr[0];
    for (int i = 0; i < n; i++) {
        arr[i]->prev = (i > 0) ? (Item*)arr[i-1] : NULL;
        arr[i]->next = (i < n - 1) ? (Item*)arr[i+1] : NULL;
    }
    list->tail = (Item*)arr[n-1];

    free(arr);
}