#ifndef DOUBLELINKEDLIST_H
#define DOUBLELINKEDLIST_H

#include <vector>

class DoubleLinkedList
{
private:
    struct Nodo {
        int valor;
        Nodo* ant;
        Nodo* sig;
        explicit Nodo(int v) : valor(v), ant(nullptr), sig(nullptr) {}
    };

    Nodo* cabeza;
    Nodo* cola;
    int n;

    Nodo* nodoEn(int indice) const;

public:
    DoubleLinkedList();
    ~DoubleLinkedList();

    void limpiar();
    void insertarAlFinal(int v);

    bool insertarEnPosicion(int indice, int v);
    bool eliminarPorValor(int v);
    bool eliminarEnPosicion(int indice);
    bool estaVacia() const { return n == 0; }

    int buscar(int v) const;
    int  tamano()  const { return n; }

    std::vector<int> aVector() const;
};

#endif // DOUBLELINKEDLIST_H
