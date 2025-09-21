#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <vector>

class LinkedList {
private:
    struct Node {
        int value;
        Node* next;
        explicit Node(int v) : value(v), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int n;

public:
    LinkedList();
    ~LinkedList();

    void append(int v);
    void clear();

    bool remove(int v);
    bool contains(int v) const;
    bool insertAt(int index, int v);
    bool isEmpty() const { return head == nullptr; }

    int  size() const { return n; }

    std::vector<int> toVector() const;
};

#endif // LINKEDLIST_H
