#include "list.h"

Item::Item() : prev(nullptr), next(nullptr), owner(nullptr) {}

Item::~Item() {
    if (owner) {
        int idx = owner->GetIndex(this);
        if (idx >= 0) {
            owner->Remove(idx);
        }
    }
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

    Item* target = GetItem(index);
    if (!target) {
        Add(item);
        return;
    }

    item->owner = this;
    item->next = target;
    item->prev = target->prev;

    if (target == head) {
        head = item;
    } else {
        target->prev->next = item;
    }
    target->prev = item;
}

void List::Clear() {
    while (head) {
        delete head;
    }
    tail = nullptr;
}

int List::GetIndex(const Item* item) const {
    int i = 0;
    for (Item* p = head; p; p = p->next, ++i)
        if (p == item) return i;
    return -1;
}