#include "LinkedList.h"
#include <cstddef>

// Inicializar punteros
LinkedList::LinkedList() : head(nullptr), tail(nullptr), n(0) {}
LinkedList::~LinkedList() { clear(); }

// agregar nodo
void LinkedList::append(int v) {
    Node* node = new Node(v);
    if (!head) head = tail = node;
    else { tail->next = node; tail = node; }
    ++n;
}

// Eliminar nodo
bool LinkedList::remove(int v) {
    if (!head) {
        return false;
    }
    if (head->value == v) {
        Node* tmp = head;
        head = head->next;

        if (!head) {
            tail = nullptr;
        }

        delete tmp;
        --n;
        return true;
    }

    Node* cur = head;
    while (cur->next && cur->next->value != v) {
        cur = cur->next;
    }

    if (!cur->next) {
        return false;
    }
    Node* tmp = cur->next;
    cur->next = tmp->next;
    if (tmp == tail) {
        tail = cur;
    }
    delete tmp;
    --n;
    return true;
}

// encontrar valor o buscar
bool LinkedList::contains(int v) const {
    Node* cur = head;
    while (cur) {
        if (cur->value == v) return true;
        cur = cur->next;
    }
    return false;
}


// limpia la lista
void LinkedList::clear() {
    Node* cur = head;

    while (cur != nullptr) {
        Node* nxt = cur->next;
        delete cur;
        cur = nxt;
    }
    head = nullptr;
    tail = nullptr;
    n = 0;
}

//visual
std::vector<int> LinkedList::toVector() const {
    std::vector<int> out; out.reserve(n);
    Node* cur = head; while (cur) { out.push_back(cur->value); cur = cur->next; }
    return out;
}

// insertar pos
bool LinkedList::insertAt(int index, int v) {
    if (index < 0 || index > n) return false;

    if (index == n) {
        append(v);
        return true;
    }
// inicio
    Node* node = new Node(v);
    if (index == 0) {
        node->next = head;
        head = node;
        if (n == 0) tail = node;
        ++n;
        return true;
    }
// en medio
    Node* cur = head;
    for (int i = 0; i < index - 1; ++i) cur = cur->next;

    node->next = cur->next;
    cur->next = node;
    ++n;
    return true;
}
