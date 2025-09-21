#include "bst.h"
#include <algorithm>

bool ArbolBST::insertar(int clave) {
    bool ok = true;
    raiz_ = insertarRecursivo(raiz_, clave, ok);
    return ok;
}

ArbolBST::Nodo* ArbolBST::insertarRecursivo(Nodo* n, int clave, bool& ok) {
    if (!n) return new Nodo(clave);
    if (clave == n->clave) { ok = false; return n; }
    if (clave < n->clave)  n->izquierdo  = insertarRecursivo(n->izquierdo,  clave, ok);
    else                   n->derecho    = insertarRecursivo(n->derecho, clave, ok);
    actualizarAltura(n);
    return n;
}

int ArbolBST::actualizarAltura(Nodo* n) {
    if (!n) return 0;
    int altIzq = alturaNodo(n->izquierdo);
    int altDer = alturaNodo(n->derecho);
    n->altura = 1 + (altIzq > altDer ? altIzq : altDer);
    return n->altura;
}

void ArbolBST::limpiar() {
    limpiarRecursivo(raiz_);
    raiz_ = nullptr;
}

void ArbolBST::limpiarRecursivo(Nodo* n) {
    if (!n) return;
    limpiarRecursivo(n->izquierdo);
    limpiarRecursivo(n->derecho);
    delete n;
}

bool ArbolBST::eliminar(int clave) {
    bool ok = false;
    raiz_ = eliminarRecursivo(raiz_, clave, ok);
    return ok;
}

ArbolBST::Nodo* ArbolBST::eliminarRecursivo(Nodo* n, int clave, bool& ok) {
    if (!n) return nullptr;

    if (clave < n->clave) {
        n->izquierdo = eliminarRecursivo(n->izquierdo, clave, ok);
    } else if (clave > n->clave) {
        n->derecho = eliminarRecursivo(n->derecho, clave, ok);
    } else {
        // Encontrado
        ok = true;
        // 0 o 1 hijo
        if (!n->izquierdo) {
            Nodo* r = n->derecho;
            delete n;
            return r;
        } else if (!n->derecho) {
            Nodo* l = n->izquierdo;
            delete n;
            return l;
        }
        //  2 hijos → reemplazar por sucesor (mínimo del subárbol derecho)
        Nodo* suc = minimoNodo(n->derecho);
        n->clave = suc->clave;
        // Borrar el sucesor duplicado en el subárbol derecho
        n->derecho = eliminarRecursivo(n->derecho, suc->clave, ok = true);
    }

    // Actualizar altura al regresar
    actualizarAltura(n);
    return n;
}

ArbolBST::Nodo* ArbolBST::minimoNodo(Nodo* n) const {
    if (!n) return nullptr;
    while (n->izquierdo) n = n->izquierdo;
    return n;
}

bool ArbolBST::buscar(int valor) const {
    return buscarRecursivo(raiz_, valor);
}

bool ArbolBST::buscarRecursivo(Nodo* nodo, int valor) const {
    if (!nodo) return false;

    if (valor == nodo->clave) return true;
    else if (valor < nodo->clave) return buscarRecursivo(nodo->izquierdo, valor);
    else return buscarRecursivo(nodo->derecho, valor);
}

QString ArbolBST::recorridoInOrden() const {
    QString resultado;
    recorridoInOrden(raiz_, resultado);
    return resultado.trimmed();
}

QString ArbolBST::recorridoPreOrden() const {
    QString resultado;
    recorridoPreOrden(raiz_, resultado);
    return resultado.trimmed();
}

QString ArbolBST::recorridoPostOrden() const {
    QString resultado;
    recorridoPostOrden(raiz_, resultado);
    return resultado.trimmed();
}

void ArbolBST::recorridoInOrden(Nodo* nodo, QString& resultado) const {
    if (!nodo) return;
    recorridoInOrden(nodo->izquierdo, resultado);
    resultado += QString::number(nodo->clave) + " ";
    recorridoInOrden(nodo->derecho, resultado);
}

void ArbolBST::recorridoPreOrden(Nodo* nodo, QString& resultado) const {
    if (!nodo) return;
    resultado += QString::number(nodo->clave) + " ";
    recorridoPreOrden(nodo->izquierdo, resultado);
    recorridoPreOrden(nodo->derecho, resultado);
}

void ArbolBST::recorridoPostOrden(Nodo* nodo, QString& resultado) const {
    if (!nodo) return;
    recorridoPostOrden(nodo->izquierdo, resultado);
    recorridoPostOrden(nodo->derecho, resultado);
    resultado += QString::number(nodo->clave) + " ";
}
