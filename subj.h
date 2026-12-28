#ifndef SUBJ_H
#define SUBJ_H

#include "list.h"

typedef enum {
    itStar = 1,
    itPlanet
} ItemType;

typedef struct {
    struct Item* prev;
    struct Item* next;
    ItemType type;
    char name[50];
    double mass;
    double diameter;
} Base;

Base* Create(ItemType t);

void Input(Base* obj);
void Print(const Base* obj);

void PrintList(const List* list);
void PrintByType(const List* list, ItemType t);
Base* FindByName(const List* list, const char* name);
void FindByDistance(const List* list, double min_d, double max_d);
void SortList(List* list);

#endif
