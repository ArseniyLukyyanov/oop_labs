#include "list.h"

void Add(List* list, Item* item)
{
    item->next = NULL;
    if (!list->head) {
        item->prev = NULL;
        list->head = list->tail = item;
    } else {
        item->prev = list->tail;
        list->tail->next = item;
        list->tail = item;
    }
}

int Count(const List* list)
{
    int count = 0;
    Item* p;
    for (p = list->head; p; p = p->next)
        count++;
    return count;
}

Item* GetItem(const List* list, int index)
{
    Item* p;
    int i;
    if (index < 0) return NULL;
    p = list->head;
    i = 0;
    while (p && i < index) {
        p = p->next;
        i++;
    }
    return (p && i == index) ? p : NULL;
}

Item* Remove(List* list, int index)
{
    Item* item = GetItem(list, index);
    if (!item) return NULL;

    if (item->prev)
        item->prev->next = item->next;
    else
        list->head = item->next;

    if (item->next)
        item->next->prev = item->prev;
    else
        list->tail = item->prev;

    item->prev = item->next = NULL;
    return item;
}

void Delete(List* list, int index)
{
    Item* item = Remove(list, index);
    if (item)
        free(item);
}

void Insert(List* list, Item* item, int index)
{
    Item* before;

    if (!list || !item) return;

    if (index <= 0) {
        item->prev = NULL;
        item->next = list->head;
        if (list->head)
            list->head->prev = item;
        list->head = item;
        if (!list->tail)
            list->tail = item;
        return;
    }

    before = GetItem(list, index - 1);
    if (!before) {
        Add(list, item);
        return;
    }

    item->prev = before;
    item->next = before->next;

    if (before->next)
        before->next->prev = item;
    else
        list->tail = item;

    before->next = item;
}

void Clear(List* list)
{
    Item* current = list->head;
    Item* next;

    while (current) {
        next = current->next;
        free(current);
        current = next;
    }
    list->head = list->tail = NULL;
}

int GetIndex(const List* list, const Item* item)
{
    int index = 0;
    Item* p;

    if (!list || !item) return -1;

    for (p = list->head; p; p = p->next, index++)
        if (p == item)
            return index;
    return -1;
}
