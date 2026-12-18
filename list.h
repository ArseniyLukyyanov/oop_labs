#ifndef LIST_H
#define LIST_H

class List;

class Item {
private:
    Item* prev;
    Item* next;
    List* owner;

    friend class List;

public:
    Item();
    virtual ~Item();

    Item* Prev() const { return prev; }
    Item* Next() const { return next; }
};

class List {
private:
    Item* head;
    Item* tail;
    friend class Item;

public:
    List();
    ~List();

    void Add(Item* item);
    void Insert(Item* item, int index);
    Item* Remove(int index);
    void Delete(int index);
    Item* GetItem(int index) const;
    int GetIndex(const Item* item) const;
    int Count() const;
    void Clear();

    Item* Head() const { return head; }
    Item* Tail() const { return tail; }
};

#endif