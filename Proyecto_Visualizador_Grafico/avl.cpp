#include "avl.h"

ArbolAVL::ArbolAVL()
    : raiz_(nullptr) {}

ArbolAVL::~ArbolAVL() {
    liberarMemoria(raiz_);
}

void ArbolAVL::liberarMemoria(Nodo* nodo) {
    if (!nodo) return;
    liberarMemoria(nodo->izquierdo);
    liberarMemoria(nodo->derecho);
    delete nodo;
}

int ArbolAVL::obtenerAltura(Nodo* nodo) const {
    return nodo ? nodo->altura : 0;
}

int ArbolAVL::obtenerBalance(Nodo* nodo) const {
    return nodo ? obtenerAltura(nodo->izquierdo) - obtenerAltura(nodo->derecho) : 0;
}

ArbolAVL::Nodo* ArbolAVL::rotacionDerecha(Nodo* y) {
    Nodo* x = y->izquierdo;
    Nodo* T2 = x->derecho;

    x->derecho = y;
    y->izquierdo = T2;

    int altIzqY = obtenerAltura(y->izquierdo);
    int altDerY = obtenerAltura(y->derecho);
    y->altura = (altIzqY > altDerY ? altIzqY : altDerY) + 1;

    int altIzqX = obtenerAltura(x->izquierdo);
    int altDerX = obtenerAltura(x->derecho);
    x->altura = (altIzqX > altDerX ? altIzqX : altDerX) + 1;

    return x;
}

ArbolAVL::Nodo* ArbolAVL::rotacionIzquierda(Nodo* x) {
    Nodo* y = x->derecho;
    Nodo* T2 = y->izquierdo;

    y->izquierdo = x;
    x->derecho = T2;

    int altIzqX = obtenerAltura(x->izquierdo);
    int altDerX = obtenerAltura(x->derecho);
    x->altura = (altIzqX > altDerX ? altIzqX : altDerX) + 1;

    int altIzqY = obtenerAltura(y->izquierdo);
    int altDerY = obtenerAltura(y->derecho);
    y->altura = (altIzqY > altDerY ? altIzqY : altDerY) + 1;

    return y;
}

ArbolAVL::Nodo* ArbolAVL::insertarRecursivo(Nodo* nodo, int clave) {
    if (!nodo) return new Nodo(clave);

    if (clave < nodo->clave)
        nodo->izquierdo = insertarRecursivo(nodo->izquierdo, clave);
    else if (clave > nodo->clave)
        nodo->derecho = insertarRecursivo(nodo->derecho, clave);
    else
        return nodo;

    // Calcular altura
    int altIzq = obtenerAltura(nodo->izquierdo);
    int altDer = obtenerAltura(nodo->derecho);
    nodo->altura = (altIzq > altDer ? altIzq : altDer) + 1;

    int balance = obtenerBalance(nodo);

    // Rotaciones
    if (balance > 1 && clave < nodo->izquierdo->clave)
        return rotacionDerecha(nodo);

    if (balance < -1 && clave > nodo->derecho->clave)
        return rotacionIzquierda(nodo);

    if (balance > 1 && clave > nodo->izquierdo->clave) {
        nodo->izquierdo = rotacionIzquierda(nodo->izquierdo);
        return rotacionDerecha(nodo);
    }

    if (balance < -1 && clave < nodo->derecho->clave) {
        nodo->derecho = rotacionDerecha(nodo->derecho);
        return rotacionIzquierda(nodo);
    }

    return nodo;
}

void ArbolAVL::insertar(int clave) {
    raiz_ = insertarRecursivo(raiz_, clave);
}
bool ArbolAVL::buscar(int clave) const {
    return buscarRecursivo(raiz_, clave);
}

bool ArbolAVL::buscarRecursivo(Nodo* nodo, int clave) const {
    if (!nodo) return false;
    if (clave == nodo->clave) return true;
    if (clave < nodo->clave) return buscarRecursivo(nodo->izquierdo, clave);
    return buscarRecursivo(nodo->derecho, clave);
}


ArbolAVL::Nodo* ArbolAVL::raiz() const {
    return raiz_;
}


void ArbolAVL::eliminar(int clave) {
    raiz_ = eliminarNodo(raiz_, clave);
}ArbolAVL::Nodo* ArbolAVL::eliminarNodo(Nodo* nodo, int clave) {
    if (!nodo) return nullptr;

    if (clave < nodo->clave)
        nodo->izquierdo = eliminarNodo(nodo->izquierdo, clave);
    else if (clave > nodo->clave)
        nodo->derecho = eliminarNodo(nodo->derecho, clave);
    else {
        // Nodo con uno o ningún hijo
        if (!nodo->izquierdo || !nodo->derecho) {
            Nodo* temp = nodo->izquierdo ? nodo->izquierdo : nodo->derecho;
            if (!temp) {
                temp = nodo;
                nodo = nullptr;
            } else {
                *nodo = *temp;
            }
            delete temp;
        } else {
            // Nodo con dos hijos: obtener el sucesor
            Nodo* temp = nodo->derecho;
            while (temp->izquierdo)
                temp = temp->izquierdo;

            nodo->clave = temp->clave;
            nodo->derecho = eliminarNodo(nodo->derecho, temp->clave);
        }
    }

    if (!nodo) return nullptr;

    // Recalcular altura
    int alturaIzq = obtenerAltura(nodo->izquierdo);
    int alturaDer = obtenerAltura(nodo->derecho);
    nodo->altura = (alturaIzq > alturaDer ? alturaIzq : alturaDer) + 1;

    int balance = obtenerBalance(nodo);

    if (balance > 1 && obtenerBalance(nodo->izquierdo) >= 0)
        return rotacionDerecha(nodo);

    if (balance > 1 && obtenerBalance(nodo->izquierdo) < 0) {
        nodo->izquierdo = rotacionIzquierda(nodo->izquierdo);
        return rotacionDerecha(nodo);
    }

    if (balance < -1 && nodo->derecho && obtenerBalance(nodo->derecho) <= 0)
        return rotacionIzquierda(nodo);

    if (balance < -1 && nodo->derecho) {
        int balDer = obtenerBalance(nodo->derecho);
        if (balDer > 0) {
            nodo->derecho = rotacionDerecha(nodo->derecho);
            return rotacionIzquierda(nodo);
        }
    }


    return nodo;
}
