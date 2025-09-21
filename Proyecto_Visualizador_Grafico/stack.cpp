#include "Stack.h"

Stack::Stack() : cima_(nullptr), n(0) {}
Stack::~Stack() { limpiar(); }

void Stack::apilar(int v) {
    Nodo* node = new Nodo(v);
    node->sig = cima_;
    cima_ = node;
    ++n;
}

bool Stack::desapilar(int &v) {
    if (!cima_) return false;
    Nodo* tmp = cima_;
    v = tmp->valor;
    cima_ = tmp->sig;
    delete tmp;
    --n;
    return true;
}

bool Stack::cima(int &v) const {
    if (!cima_) return false;
    v = cima_->valor;
    return true;
}

void Stack::limpiar() {
    while (cima_) {
        Nodo* nxt = cima_->sig;
        delete cima_;
        cima_ = nxt;
    }
    n = 0;
}

std::vector<int> Stack::aVector() const {
    std::vector<int> out; out.reserve(n);
    for (Nodo* cur = cima_; cur; cur = cur->sig) out.push_back(cur->valor);
    return out;
}
