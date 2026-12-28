#ifndef LIST_H
#define LIST_H

#include <stdio.h>
#include <stdlib.h>

typedef struct Item {
    struct Item* prev;
    struct Item* next;
} Item;

typedef struct List {
    Item* head;
    Item* tail;
} List;

void  Add(List* list, Item* item);
void  Insert(List* list, Item* item, int index);
Item* Remove(List* list, int index);
void  Delete(List* list, int index);
Item* GetItem(const List* list, int index);
int   GetIndex(const List* list, const Item* item);
int   Count(const List* list);
void  Clear(List* list);

#endif
