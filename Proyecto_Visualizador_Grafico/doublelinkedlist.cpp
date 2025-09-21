#include "DoubleLinkedList.h"
#include <cstddef>

DoubleLinkedList::DoubleLinkedList() : cabeza(nullptr), cola(nullptr), n(0) {}
DoubleLinkedList::~DoubleLinkedList() {
    limpiar();
}
void DoubleLinkedList::insertarAlFinal(int v) {
    Nodo* node = new Nodo(v);
    if (!cabeza) {
        cabeza = cola = node;
    } else {
        node->ant = cola;
        cola->sig = node;
        cola = node;
    }
    ++n;
}

bool DoubleLinkedList::insertarEnPosicion(int indice, int v) {
    if (indice < 0 || indice > n) return false;

    if (indice == n) {
        insertarAlFinal(v);
        return true;
    }
    // inicio
    if (indice == 0) {
        Nodo* node = new Nodo(v);
        node->sig = cabeza;
        if (cabeza) cabeza->ant = node;
        cabeza = node;
        if (n == 0) cola = node;
        ++n;
        return true;
    }
// enmedio
    Nodo* cur = nodoEn(indice);
    if (!cur) return false;
    Nodo* prev = cur->ant;

    Nodo* node = new Nodo(v);
    node->ant = prev;
    node->sig = cur;
    prev->sig = node;
    cur->ant = node;
    ++n;
    return true;
}

bool DoubleLinkedList::eliminarPorValor(int v) {
    if (!cabeza) return false;

    Nodo* cur = cabeza;

    while (cur && cur->valor != v) {
        cur = cur->sig;
    }

    if (!cur) return false;

    //conectar cabeza
    if (cur->ant) {
        cur->ant->sig = cur->sig;
    } else {
        cabeza = cur->sig;
    }
  // conectar final
    if (cur->sig) {
        cur->sig->ant = cur->ant;
    } else {
        cola = cur->ant;
    }

    delete cur;
    --n;
    return true;
}


bool DoubleLinkedList::eliminarEnPosicion(int indice) {
    if (indice < 0 || indice >= n) return false;

    Nodo* cur = nodoEn(indice);
    if (!cur) return false;

    if (cur->ant) {
        cur->ant->sig = cur->sig;
    } else {
        cabeza = cur->sig;
    }

    if (cur->sig) {
        cur->sig->ant = cur->ant;
    } else {
        cola = cur->ant;
    }

    delete cur;
    --n;
    return true;
}


int DoubleLinkedList::buscar(int v) const {
    int i = 0;
    for (Nodo* cur = cabeza; cur; cur = cur->sig, ++i) {
        if (cur->valor == v) return i;
    }
    return -1;
}

void DoubleLinkedList::limpiar() {
    Nodo* cur = cabeza;
    while (cur) {
        Nodo* nxt = cur->sig;
        delete cur;
        cur = nxt;
    }
    cabeza = cola = nullptr;
    n = 0;
}

std::vector<int> DoubleLinkedList::aVector() const {
    std::vector<int> out;
    out.reserve(n);
    for (Nodo* cur = cabeza; cur; cur = cur->sig) out.push_back(cur->valor);
    return out;
}

// posiciones
DoubleLinkedList::Nodo* DoubleLinkedList::nodoEn(int indice) const {
    if (indice < 0 || indice >= n) return nullptr;
 //mitad 1
    if (indice <= n/2) {
        Nodo* cur = cabeza;
        for (int i = 0; i < indice; ++i) cur = cur->sig;
        return cur;
    } else {
        //mitad 2
        Nodo* cur = cola;
        for (int i = n - 1; i > indice; --i) cur = cur->ant;
        return cur;
    }
}
