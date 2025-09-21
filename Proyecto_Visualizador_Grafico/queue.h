#ifndef QUEUE_H
#define QUEUE_H

#include <vector>

class Queue
{
private:
    struct Nodo {
        int valor;
        Nodo* sig;
        explicit Nodo(int v) : valor(v), sig(nullptr) {}
    };

    Nodo* frente_;
    Nodo* final_;
    int n;

public:
    Queue();
    ~Queue();

    void encolar(int v);
    void limpiar();

    bool desencolar(int &v);
    bool frente(int &v) const;
    bool estaVacia() const { return n == 0; }

    int  tamano()   const { return n; }

    std::vector<int> aVector() const;
};

#endif // QUEUE_H
