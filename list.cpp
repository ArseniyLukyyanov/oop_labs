#include "list.h"

Item::Item() : prev(nullptr), next(nullptr), owner(nullptr) {}

Item::~Item() {
    if (owner) {
        if (prev) prev->next = next;
        else owner->head = next;

        if (next) next->prev = prev;
        else owner->tail = prev;
    }
    prev = next = nullptr;
    owner = nullptr;
}

List::List() : head(nullptr), tail(nullptr) {}

List::~List() { Clear(); }

void List::Add(Item* item) {
    if (!item) return;
    item->owner = this;
    item->prev = tail;
    item->next = nullptr;
    if (tail) tail->next = item;
    if (!head) head = item;
    tail = item;
}

int List::Count() const {
    int n = 0;
    for (Item* p = head; p; p = p->next) ++n;
    return n;
}

Item* List::GetItem(int index) const {
	if (index < 0) return nullptr;
    Item* p = head;
    for (int i = 0; i < index && p; ++i) p = p->next;
    return p;
}

Item* List::Remove(int index) {
    Item* item = GetItem(index);
    if (!item) return nullptr;
    if (item->prev) item->prev->next = item->next;
    if (item->next) item->next->prev = item->prev;
    if (head == item) head = item->next;
    if (tail == item) tail = item->prev;
    item->prev = item->next = nullptr;
    item->owner = nullptr;
    return item;
}

void List::Delete(int index) {
    Item* item = Remove(index);
    if (item) delete item;
}

void List::Insert(Item* item, int index) {
    if (!item) return;
    if (!head) {
        Add(item);
        return;
    }
	if (index < 0) { //
        Add(item); //_ Вставка в отрицательную позицию выполняется как Add
        return; //
    } //
    if (index == 0) { //
        item->owner = this; //
        item->prev = nullptr; //
        item->next = head; //
        head->prev = item; //
        head = item; //
        return; //
    } //
    Item* before = GetItem(index - 1);
    if (!before) {
        Add(item);
        return;
    }
    item->owner = this;
    item->prev = before;
    item->next = before->next;
    if (before->next) before->next->prev = item;
    else tail = item;
    before->next = item;
}

void List::Clear() { //
    while (head) { //
        Item* tmp = head; //
        head = head->next; //
        delete tmp; //
    } //
    tail = nullptr; //
} //

int List::GetIndex(const Item* item) const {
    int i = 0;
    for (Item* p = head; p; p = p->next, ++i)
        if (p == item) return i;
    return -1;
}