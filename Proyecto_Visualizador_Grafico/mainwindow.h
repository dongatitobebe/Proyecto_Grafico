#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsLineItem>
#include <QGraphicsRectItem>
#include <QTimer>
#include <QHash>
#include <QPointF>

#include "LinkedList.h"
#include "DoubleLinkedList.h"
#include "Stack.h"
#include "Queue.h"
#include "bst.h"
#include "avl.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_B_SalirDelSistema_clicked();
    void on_B_IngresarVisualizador_clicked();
    void on_B_SalirMenu_clicked();
    void on_B_SeleccionarEstrutura_clicked();
    void on_Cb_ModoOscuro_stateChanged(int state);
    void on_B_IngresarValor_clicked();
    void on_Sb_EliminarValor_clicked();
    void on_B_BuscarValor_clicked();
    void on_B_Abrir_clicked();
    void on_B_Guardar_clicked();
    void on_B_VerDatos_clicked();
    void on_B_AddArbol_clicked();


    void on_B_EliminarArbol_clicked();
    void on_B_BuscarArbol_clicked();

    // void on_B_AddAVL_clicked();

    void on_B_ADDAVL_clicked();

    void on_B_EliminarAvl_clicked();

    void on_B_BuscarAvl_clicked();

    void on_B_ConvertirAVL_clicked();
 void on_B_ConvertirBST_clicked();
private:
    Ui::MainWindow *ui;

    QGraphicsScene* scene = nullptr;

    void drawList();
    void drawArrow(const QPointF &from, const QPointF &to);
    void aplicarModoClaro();
    void aplicarModoOscuro();

    QString estructuraSeleccionada;

    // *-*-*-*-*-*-*-*-*-* Lista enlazada simple *-*-*-*-*-*-*-*-*-*-*

    LinkedList list;

    bool linkedListTieneDatos() const;

    int indexOfValueInList(int v) const;

    void resetLinkedListState();
    void animateDeleteAtIndex(int index, int value);
    void animateSearchValue(int value);

    QGraphicsRectItem* searchCursor = nullptr;
    QTimer* searchTimer = nullptr;
    bool buscando = false;

    // *-*-*-*-*-*-*-*-*-*-* Lista enlazada doble *-*-*-*-*-*-*-*-*-*-*

    DoubleLinkedList dll;

    int índiceDeValorEnListaDobles(int v) const;

    void dibujarListaDoble();
    void reiniciarEstadoListaDoble();
    void animarEliminarEnÍndice_Doble(int index, int value);
    void valorDeBúsquedaAnimado_Doble(int value);

    // *-*-*-*-*-*-*-*-*-*-*-* Stack *-*-*-*-*-*-*-*-*-*-*-*-*-*

    Stack pila;

    void dibujarStack();
    void restablecerEstadoPila();
    void valorDeBúsquedaAnimado_Pila(int value);
    void animatePop_Stack();

    int índiceDeValorEnPila(int v) const;

    // *-*-*-*-*-*-*-*-*-*-*-*-*-*-* Queue *-*-*-*-*-*-*-*-*-*-*-*-*-*

    Queue cola;

    void dibujarQueue();
    void restablecerEstadoDeCola();
    void animarDesencolar_Cola();
    void valorDeBúsquedaAnimado_Cola(int v);

    int índiceDeValorEnCola(int v) const;

    // *-*-*-*-*-*-*-*-*-*-*-*-*-*-* archivos *-*-*-*-*-*-*-*-*-*-*-*-*

    QHash<QString, QString> ultimaRutaPorTipo;

    bool guardarEstructuraATxt(const QString& fileName);
    bool cargarEstructuraDesdeTxt(const QString& fileName);
    bool guardarRapidoSiPosible();

    void cargarValoresEnEstructura(const QString& tipo, const QVector<int>& vals);
    void aplicarSeleccionYRedibujar(const QString& tipo);
    void guardarComo();

    QString datosEstructuraActual() const;
    QString estructuraActualComoTipo() const;
    QVector<int> valoresDeEstructuraActual() const;

    // =================================== BST ============================

    ArbolBST bst;

    void dibujarBST();
    void organizarBST(ArbolBST::Nodo* n, int profundidad, int& xContador,
                      QHash<ArbolBST::Nodo*, QPointF>& posiciones,
                      QHash<ArbolBST::Nodo*, int>& mapaProfundidad,
                      QHash<ArbolBST::Nodo*, int>& mapaAltura,
                      QHash<ArbolBST::Nodo*, int>& mapaBalance);
    void dibujarFlecha(const QPointF& a, const QPointF& b);
    void dibujarIndicadoresBalance(const QPointF& pNodo,
                                   int anchoNodo, int altoNodo,
                                   int hIzq, int hDer, int bf,
                                   bool esRaiz);
    void reiniciarEstadoBST();
    void recolectarBSTPreorden(ArbolBST::Nodo* n, QVector<int>& out) const;
    void animarEliminacionNodoBST(int valor);
    void actualizarRecorridosBST();

    bool bstTieneDatos() const;



    ArbolAVL avl;
    void dibujarAVL();

    void organizarAVL(ArbolAVL::Nodo* n,
                      int profundidad,
                      int& xContador,
                      QHash<ArbolAVL::Nodo*, QPointF>& posiciones,
                      QHash<ArbolAVL::Nodo*, int>& mapaProfundidad,
                      QHash<ArbolAVL::Nodo*, int>& mapaAltura,
                      QHash<ArbolAVL::Nodo*, int>& mapaBalance);

    void recolectarAVLPreorden(ArbolAVL::Nodo* nodo, QVector<int>& v) const;
    void reiniciarEstadoAVL();
    bool avlTieneDatos() const;
    void animarEliminacionNodoAVL(int valor);
 void recorrerEInsertarDesdeBST(ArbolBST::Nodo* nodo);

 void recorrerInordenAVLAnimacion(ArbolAVL::Nodo* nodo, QVector<int>& claves);
 void recorrerInordenBSTAnimacion(ArbolBST::Nodo* nodo, QVector<int>& claves);



};

#endif // MAINWINDOW_H
