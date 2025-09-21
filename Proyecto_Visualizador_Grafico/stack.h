#ifndef STACK_H
#define STACK_H

#include <vector>

class Stack
{
private:
    struct Nodo {
        int valor;
        Nodo* sig;
        explicit Nodo(int v) : valor(v), sig(nullptr) {}
    };

    Nodo* cima_;
    int n;

public:
    Stack();
    ~Stack();

    void apilar(int v);
    void limpiar();

    bool desapilar(int &v);
    bool cima(int &v) const;
    bool estaVacia() const { return n == 0; }

    int  tamano()   const { return n; }

    std::vector<int> aVector() const;
};

#endif // STACK_H
