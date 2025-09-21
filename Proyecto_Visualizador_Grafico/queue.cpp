#include "Queue.h"

Queue::Queue() : frente_(nullptr), final_(nullptr), n(0) {}
Queue::~Queue() { limpiar(); }

void Queue::encolar(int v) {
    Nodo* node = new Nodo(v);
    if (!frente_) {
        frente_ = final_ = node;
    } else {
        final_->sig = node;
        final_ = node;
    }
    ++n;
}

bool Queue::desencolar(int &v) {
    if (!frente_) return false;
    Nodo* tmp = frente_;
    v = tmp->valor;
    frente_ = frente_->sig;
    if (!frente_) final_ = nullptr;
    delete tmp;
    --n;
    return true;
}

bool Queue::frente(int &v) const {
    if (!frente_) return false;
    v = frente_->valor;
    return true;
}

void Queue::limpiar() {
    while (frente_) {
        Nodo* nxt = frente_->sig;
        delete frente_;
        frente_ = nxt;
    }
    final_ = nullptr;
    n = 0;
}

std::vector<int> Queue::aVector() const {
    std::vector<int> out; out.reserve(n);
    for (Nodo* cur = frente_; cur; cur = cur->sig) out.push_back(cur->valor);
    return out;
}
