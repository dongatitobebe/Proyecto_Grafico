#ifndef ARBOLBST_H
#define ARBOLBST_H

#include <QHash>
#include <QPointF>

class ArbolBST {
public:
    struct Nodo {
        int clave;
        Nodo* izquierdo;
        Nodo* derecho;
        int altura;
        Nodo(int c): clave(c), izquierdo(nullptr), derecho(nullptr), altura(1) {}
    };

    ArbolBST(): raiz_(nullptr) {}
    ~ArbolBST() { limpiar(); }

    bool insertar(int clave);
    bool eliminar(int clave);
    bool buscar(int valor) const;
    void limpiar();

    Nodo* raiz() const { return raiz_; }

    static int alturaNodo(Nodo* n) { return n ? n->altura : 0; }
    static int balanceNodo(Nodo* n) { return n ? alturaNodo(n->izquierdo) - alturaNodo(n->derecho) : 0; }

    QString recorridoInOrden() const;
    QString recorridoPreOrden() const;
    QString recorridoPostOrden() const;

private:
    Nodo* raiz_;
    Nodo* insertarRecursivo(Nodo* n, int clave, bool& ok);
    Nodo* eliminarRecursivo(Nodo* n, int clave, bool& ok);
    Nodo* minimoNodo(Nodo* n) const;

    int  actualizarAltura(Nodo* n);
    bool buscarRecursivo(Nodo* nodo, int valor) const;
    void limpiarRecursivo(Nodo* n);
    void recorridoInOrden(Nodo* nodo, QString& resultado) const;
    void recorridoPreOrden(Nodo* nodo, QString& resultado) const;
    void recorridoPostOrden(Nodo* nodo, QString& resultado) const;

};

#endif // ARBOLBST_H
