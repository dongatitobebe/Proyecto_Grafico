#ifndef AVL_H
#define AVL_H
#include "QList"
class ArbolAVL {
public:
    struct Nodo {
        int clave;
        Nodo* izquierdo;
        Nodo* derecho;
        int altura;

        Nodo(int valor)
            : clave(valor), izquierdo(nullptr), derecho(nullptr), altura(1) {}
    };

    ArbolAVL();
    ~ArbolAVL();

    void insertar(int clave);
    void eliminar(int clave);
    bool buscar(int clave) const;
    Nodo* raiz() const;
    int obtenerBalance(Nodo* nodo) const;
    bool buscarAnimado(int clave, QList<Nodo*>& recorrido);


private:
    Nodo* raiz_;
    Nodo* insertarRecursivo(Nodo* nodo, int clave);
    Nodo* eliminarNodo(Nodo* nodo, int clave);
    Nodo* rotacionDerecha(Nodo* y);
    Nodo* rotacionIzquierda(Nodo* x);
    int obtenerAltura(Nodo* nodo) const;

    void liberarMemoria(Nodo* nodo);
     bool buscarRecursivo(Nodo* nodo, int clave) const;
};

#endif // AVL_H
