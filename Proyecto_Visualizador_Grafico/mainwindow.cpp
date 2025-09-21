#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QMessageBox>
#include <QGraphicsTextItem>
#include <QPen>
#include <QBrush>
#include <QtMath>
#include <QTimer>
#include <QFileDialog>
#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QSpinBox>
#include <QLabel>
#include <QDebug>
#include <QTextEdit>
#include <QFont>
#include <QFile>
#include <QTextStream>
#include <QDir>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Habilitar arrastre con la mano
    ui->graphicsView->setDragMode(QGraphicsView::ScrollHandDrag);

    // Habilitar zoom con la rueda
    ui->graphicsView->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    ui->graphicsView->setResizeAnchor(QGraphicsView::AnchorUnderMouse);

    aplicarModoClaro();
    connect(ui->Cb_ModoOscuro, &QCheckBox::stateChanged, this, &MainWindow::on_Cb_ModoOscuro_stateChanged);

    estructuraSeleccionada.clear();
    scene = new QGraphicsScene(this);
    ui->graphicsView->setScene(scene);
    ui->graphicsView->setRenderHint(QPainter::Antialiasing, true);

    drawList();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_B_SalirDelSistema_clicked()
{
    QMessageBox::StandardButton respuesta = QMessageBox::question(this, "Confirmar", "¿Está seguro que desea salir de la App?", QMessageBox::Yes | QMessageBox::No);
    if (respuesta == QMessageBox::Yes) {
        close();
    }
}


void MainWindow::on_B_IngresarVisualizador_clicked()
{
    QMessageBox::StandardButton respuesta = QMessageBox::question(this, "Bienvenido", "Bienvenido al Visualizador Grafico", QMessageBox::Yes | QMessageBox::No);
    if (respuesta == QMessageBox::Yes) {
        ui->Sw_Menu->setCurrentIndex(1);
    }

}


void MainWindow::on_B_SalirMenu_clicked()
{
    QMessageBox::StandardButton respuesta =
        QMessageBox::warning(this, "Salir del menú",
                             " Está a punto de salir al menú principal.\n\n"
                             "Perderá todos los cambios realizados y la información agregada.\n"
                             "¿Desea continuar?",
                             QMessageBox::Yes | QMessageBox::No);

    if (respuesta == QMessageBox::Yes) {
        ui->Sw_Menu->setCurrentIndex(0);
        ui->stackedWidget->setCurrentIndex(0);
        ui->Cb_Estructura->setCurrentIndex(0);
        ui->Lb_Estructura->setText("Seleccione una estructura");
        estructuraSeleccionada.clear();
        list.clear();
        dll.limpiar();
        ui->Sb_Ingresar->setValue(0);
        ui->Sb_Eliminar->setValue(0);
        ui->Sb_buscar->setValue(0);
        ui->Te_RecoridosBST->clear();

        if (scene) scene->clear();
        drawList();
    }
}

void MainWindow::on_B_SeleccionarEstrutura_clicked()
{
    const QString opcion   = ui->Cb_Estructura->currentText();
    const QString anterior = estructuraSeleccionada;

    if (opcion != anterior) {
        if (anterior == "Linked List" && linkedListTieneDatos()) {
            QMessageBox::StandardButton r = QMessageBox::warning(
                this,
                "Cambiar de estructura",
                " Está a punto de cambiar de estructura.\n\n"
                "Perderá todos los cambios realizados en la lista enlazada simple.\n"
                "¿Desea continuar?",
                QMessageBox::Yes | QMessageBox::No
                );
            if (r == QMessageBox::No) {
                return;
            }
            resetLinkedListState();
            ultimaRutaPorTipo.remove("Linked List");
        }

        if (anterior == "Double Linked List" && !dll.estaVacia()) {
            QMessageBox::StandardButton r = QMessageBox::warning(
                this,
                "Cambiar de estructura",
                " Está a punto de cambiar de estructura.\n\n"
                "Perderá todos los cambios realizados en la lista doblemente enlazada.\n"
                "¿Desea continuar?",
                QMessageBox::Yes | QMessageBox::No
                );
            if (r == QMessageBox::No) {
                return;
            }
            reiniciarEstadoListaDoble();
            ultimaRutaPorTipo.remove("Double Linked List");
        }

        if (anterior == "Stack" && pila.tamano() > 0) {
            auto r = QMessageBox::warning(this, "Cambiar de estructura",
                                          " Está a punto de cambiar de estructura.\n\n"
                                          "Perderá todos los cambios realizados en la pila.\n"
                                          "¿Desea continuar?", QMessageBox::Yes | QMessageBox::No);
            if (r == QMessageBox::No) return;
            restablecerEstadoPila();
            ultimaRutaPorTipo.remove("Stack");
        }

        if (anterior == "Queue" && cola.tamano() > 0) {
            auto r = QMessageBox::warning(this, "Cambiar de estructura",
                                          " Está a punto de cambiar de estructura.\n\n"
                                          "Perderá todos los cambios realizados en la cola.\n"
                                          "¿Desea continuar?",
                                          QMessageBox::Yes | QMessageBox::No);
            if (r == QMessageBox::No) return;
            restablecerEstadoDeCola();
            ultimaRutaPorTipo.remove("Queue");
        }

        if (anterior == "BST" && bstTieneDatos()) {
            auto r = QMessageBox::warning(
                this, "Cambiar de estructura",
                " Está a punto de cambiar de estructura.\n\n"
                "Perderá todos los cambios realizados en el BST.\n"
                "¿Desea continuar?",
                QMessageBox::Yes | QMessageBox::No
                );
            if (r == QMessageBox::No) return;
            reiniciarEstadoBST();

            ultimaRutaPorTipo.remove("BST");
        }

        if (anterior == "AVL" && avlTieneDatos()) {
            auto r = QMessageBox::warning(
                this, "Cambiar de estructura",
                " Está a punto de cambiar de estructura.\n\n"
                "Perderá todos los cambios realizados en el árbol AVL.\n"
                "¿Desea continuar?",
                QMessageBox::Yes | QMessageBox::No
                );
            if (r == QMessageBox::No) return;
            reiniciarEstadoAVL();
            ultimaRutaPorTipo.remove("AVL");
        }


        if (opcion == "Queue" && anterior != "Queue") {
            restablecerEstadoDeCola();
        }

        if (opcion == "Stack" && anterior != "Stack") {
            restablecerEstadoPila();
        }

        if (opcion == "Linked List" && anterior != "Linked List") {
            resetLinkedListState();
        }
        if (opcion == "Double Linked List" && anterior != "Double Linked List") {
            reiniciarEstadoListaDoble();
        }
        if (opcion == "BST" && anterior != "BST") {
            reiniciarEstadoBST();
        }

        if (opcion == "AVL" && anterior != "AVL") {
            reiniciarEstadoAVL();
        }

    }

    estructuraSeleccionada = opcion;
    ultimaRutaPorTipo.remove(opcion);
    ui->Lb_Estructura->setText(opcion);

    ui->Te_RecoridosBST->clear();


    if (opcion == "Stack" || opcion == "Queue" ||
        opcion == "Linked List" || opcion == "Double Linked List")
    {
        ui->stackedWidget->setCurrentIndex(1);
    }
    else if (opcion == "BST") {
        ui->stackedWidget->setCurrentIndex(2);
    } else if (opcion == "AVL") {
        ui->stackedWidget->setCurrentIndex(3);
    }


    if (estructuraSeleccionada == "Linked List") {
        drawList();
    } else if (estructuraSeleccionada == "Double Linked List") {
        dibujarListaDoble();
    } else if (estructuraSeleccionada == "Stack") {
        dibujarStack();
    } else if (estructuraSeleccionada == "Queue") {
        dibujarQueue();
    }else if (estructuraSeleccionada == "BST") {
        dibujarBST();
    }else if (estructuraSeleccionada == "AVL") {
        dibujarAVL();

    }else {
        if (scene) {
            scene->clear();
            scene->setSceneRect(0, 0,
                                ui->graphicsView->viewport()->width(),
                                ui->graphicsView->viewport()->height());
            ui->graphicsView->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
        }
    }
}



bool MainWindow::linkedListTieneDatos() const
{
    return !list.isEmpty();
}

void MainWindow::resetLinkedListState()
{
    list.clear();
    if (scene) scene->clear();
    if (ui->Sb_Ingresar) ui->Sb_Ingresar->setValue(0);
    if (ui->Sb_Eliminar) ui->Sb_Eliminar->setValue(0);
    if (ui->Sb_buscar) ui->Sb_buscar->setValue(0);
}

void MainWindow::aplicarModoClaro()
{
    this->setStyleSheet(R"(
        QWidget {
            background-color: #f0f4f8;
            font-family: 'Arial';
        }

        QLabel {
            color: #2c3e50;
            font-family: 'Arial Black';
        }

        QComboBox {
            border: 2px solid #3498db;
            border-radius: 6px;
            padding: 4px;
            background-color: white;
            color: #2c3e50;
            font-family: 'Arial';
        }

        QComboBox:hover {
            border: 2px solid #2980b9;
        }

        QComboBox::drop-down {
            border: none;
        }

        QPushButton {
            background-color: #3498db;
            color: white;
            border-radius: 8px;
            padding: 6px 12px;
            font-family: 'Arial';
        }

        QPushButton:hover {
            background-color: #2980b9;
        }

        QStackedWidget {
            background-color: #ecf0f1;
            border: 1px solid #bdc3c7;
            border-radius: 10px;
        }

        QGraphicsView {
            border: 2px solid #3498db;
            border-radius: 8px;
            background-color: #e0f7fa;
        }

        QCheckBox {
            color: #34495e;
            font-family: 'Arial';
        }
    )");
}

void MainWindow::aplicarModoOscuro()
{
    this->setStyleSheet(R"(
        QWidget {
            background-color: #121212;
            color: #e0e0e0;
            font-family: 'Arial';
        }

        QLabel {
            color: #f5f5f5;
            font-family: 'Arial Black';
        }

        QComboBox {
            border: 2px solid #BB86FC;
            border-radius: 6px;
            padding: 4px;
            background-color: #1e1e1e;
            color: #ffffff;
            font-family: 'Arial';
        }

        QComboBox:hover {
            border: 2px solid #985EFF;
        }

        QComboBox::drop-down {
            border: none;
        }

        QPushButton {
            background-color: #BB86FC;
            color: white;
            border-radius: 8px;
            padding: 6px 12px;
            font-family: 'Arial';
        }

        QPushButton:hover {
            background-color: #985EFF;
        }

        QStackedWidget {
            background-color: #1e1e1e;
            border: 1px solid #3c3c3c;
            border-radius: 10px;
        }

        QGraphicsView {
            border: 2px solid #BB86FC;
            border-radius: 8px;
            background-color: #2e2e2e;
        }

        QCheckBox {
            color: #e0e0e0;
            font-family: 'Arial';
        }
    )");
}

void MainWindow::on_Cb_ModoOscuro_stateChanged(int state)
{
    if (state == Qt::Checked) {
        aplicarModoOscuro();
    } else {
        aplicarModoClaro();
    }
}

void MainWindow::on_B_IngresarValor_clicked()
{
    if (estructuraSeleccionada != "Linked List" &&
        estructuraSeleccionada != "Double Linked List" &&
        estructuraSeleccionada != "Stack" &&
        estructuraSeleccionada != "Queue")
    {
        QMessageBox::information(this, "Insertar",
                                 "Primero seleccione 'Linked List', 'Double Linked List' o 'Stack' o 'Queue'.");
        return;
    }

    const int valor = ui->Sb_Ingresar->value();

    if (estructuraSeleccionada == "Stack") {
        pila.apilar(valor);
        dibujarStack();
        return;
    }

    if (estructuraSeleccionada == "Queue") {
        const int valor = ui->Sb_Ingresar->value();
        cola.encolar(valor);
        dibujarQueue();
        return;
    }

    QDialog dlg(this);
    dlg.setWindowTitle("Insertar valor");
    dlg.setModal(true);

    auto *vbox = new QVBoxLayout(&dlg);

    auto *lblWhere = new QLabel("¿Dónde desea insertar el valor?");
    vbox->addWidget(lblWhere);

    auto *cbModo = new QComboBox();
    cbModo->addItem("Tail");
    cbModo->addItem("Por posición");
    vbox->addWidget(cbModo);

    auto *hIndex = new QHBoxLayout();
    auto *lblPos = new QLabel("Posición (0 .. n):");
    auto *sbIndex = new QSpinBox();

    int tam = (estructuraSeleccionada == "Linked List") ? list.size() : dll.tamano();
    sbIndex->setRange(0, tam);
    sbIndex->setValue(tam);
    sbIndex->setEnabled(false);

    hIndex->addWidget(lblPos);
    hIndex->addWidget(sbIndex);
    vbox->addLayout(hIndex);

    auto *btns = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    vbox->addWidget(btns);

    connect(cbModo, &QComboBox::currentTextChanged, &dlg, [=](const QString &txt){
        sbIndex->setEnabled(txt == "Por posición");
    });
    connect(btns, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(btns, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    if (dlg.exec() != QDialog::Accepted) {
        return;
    }

    bool ok = false;

    if (estructuraSeleccionada == "Linked List") {
        if (cbModo->currentText() == "Tail") {
            list.append(valor);
            ok = true;
        } else {
            const int index = sbIndex->value();
            ok = list.insertAt(index, valor);
            if (!ok) {
                QMessageBox::warning(this, "Insertar", "Índice inválido.");
                return;
            }
        }
        drawList();
    }
    else if (estructuraSeleccionada == "Double Linked List") {
        if (cbModo->currentText() == "Tail") {
            dll.insertarAlFinal(valor);
            ok = true;
        } else {
            const int index = sbIndex->value();
            ok = dll.insertarEnPosicion(index, valor);
            if (!ok) {
                QMessageBox::warning(this, "Insertar", "Índice inválido.");
                return;
            }
        }
        dibujarListaDoble();
    }
}

void MainWindow::drawArrow(const QPointF &from, const QPointF &to)
{
    QPen pen(Qt::black, 2);
    scene->addLine(QLineF(from, to), pen);

    const qreal size = 8;
    QLineF line(from, to);
    double angle = std::atan2(-line.dy(), line.dx());

    QPointF p1 = to + QPointF(-size * std::cos(angle) - size/2.0 * std::sin(angle),
                              size * std::sin(angle) - size/2.0 * std::cos(angle));
    QPointF p2 = to + QPointF(-size * std::cos(angle) + size/2.0 * std::sin(angle),
                              size * std::sin(angle) + size/2.0 * std::cos(angle));
    QPolygonF arrowHead;
    arrowHead << to << p1 << p2;
    scene->addPolygon(arrowHead, pen, QBrush(Qt::black));
}

void MainWindow::drawList()
{
    scene->clear();

    if (estructuraSeleccionada != "Linked List") {
        scene->setSceneRect(0, 0,
                            ui->graphicsView->viewport()->width(),
                            ui->graphicsView->viewport()->height());
        ui->graphicsView->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
        return;
    }

    const int nodeW = 80;
    const int nodeH = 40;
    const int gap   = 60;

    const int viewW = ui->graphicsView->viewport()->width();
    const int viewH = ui->graphicsView->viewport()->height();

    const int centerY = viewH / 2;
    const int startY  = centerY - nodeH / 2;

    if (list.isEmpty()) {
        QGraphicsTextItem* txt = scene->addText("Lista vacía");
        QRectF tbr = txt->boundingRect();
        txt->setPos((viewW - tbr.width())/2.0, centerY - 80);

        QGraphicsTextItem* h = scene->addText("head = nullptr");
        h->setPos((viewW - h->boundingRect().width())/2.0, centerY - 40);

        QGraphicsTextItem* t = scene->addText("tail = nullptr");
        t->setPos((viewW - t->boundingRect().width())/2.0, centerY - 20);

        scene->setSceneRect(scene->itemsBoundingRect().adjusted(-20, -20, 20, 20));
        ui->graphicsView->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
        return;
    }

    const auto values = list.toVector();
    const int count = static_cast<int>(values.size());

    const int totalWidth = count * nodeW + (count - 1) * gap;

    int startX = (viewW - totalWidth) / 2;
    if (startX < 20) startX = 20;

    for (int i = 0; i < count; ++i) {
        const int x = startX + i * (nodeW + gap);
        const int y = startY;

        QPen pen(Qt::black);
        QBrush brush(Qt::white);
        scene->addRect(x, y, nodeW, nodeH, pen, brush);

        auto* text = scene->addText(QString::number(values[i]));
        QRectF tr = text->boundingRect();
        text->setPos(x + (nodeW - tr.width())/2.0, y + (nodeH - tr.height())/2.0);

        if (i == 0) {
            auto* lblHead = scene->addText("head");
            lblHead->setDefaultTextColor(Qt::darkGreen);
            lblHead->setPos(x, y - 30);
            drawArrow(QPointF(x + 15, y - 10), QPointF(x + 15, y));
        }
        if (i == count - 1) {
            auto* lblTail = scene->addText("tail");
            lblTail->setDefaultTextColor(Qt::darkMagenta);
            lblTail->setPos(x + nodeW - 35, y - 30);
            drawArrow(QPointF(x + nodeW - 15, y - 10), QPointF(x + nodeW - 15, y));
        }

        QPointF rightCenter(x + nodeW, y + nodeH/2.0);
        if (i < count - 1) {
            drawArrow(rightCenter, QPointF(x + nodeW + gap/2.0, y + nodeH/2.0));
        } else {
            QPointF endPoint(x + nodeW + gap/2.0, y + nodeH/2.0);
            drawArrow(rightCenter, endPoint);

            auto* nullBox = scene->addRect(endPoint.x() + 10, y + nodeH/2.0 - 10,
                                           30, 20, pen, QBrush(Qt::NoBrush));
            auto* nullTxt = scene->addText("∅");
            QRectF br = nullTxt->boundingRect();
            nullTxt->setPos(endPoint.x() + 10 + (30 - br.width())/2.0,
                            y + nodeH/2.0 - 10 + (20 - br.height())/2.0);

            auto* lblNull = scene->addText("nullptr");
            lblNull->setDefaultTextColor(Qt::gray);
            lblNull->setPos(endPoint.x() + 50, y + nodeH/2.0 - 12);
        }
    }

    scene->setSceneRect(scene->itemsBoundingRect().adjusted(-20, -20, 20, 20));
    ui->graphicsView->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
}

int MainWindow::indexOfValueInList(int v) const
{
    const auto values = list.toVector();
    for (int i = 0; i < (int)values.size(); ++i) {
        if (values[i] == v) return i;
    }
    return -1;
}

void MainWindow::animateDeleteAtIndex(int index, int value)
{
    const int nodeW = 80;
    const int nodeH = 40;
    const int gap   = 60;

    const int viewW = ui->graphicsView->viewport()->width();
    const int viewH = ui->graphicsView->viewport()->height();

    const auto values = list.toVector();
    const int count = (int)values.size();

    if (index < 0 || index >= count) {
        QMessageBox::warning(this, "Eliminar", "Índice fuera de rango.");
        return;
    }

    if (ui->B_IngresarValor)  ui->B_IngresarValor->setEnabled(false);
    if (ui->B_BuscarValor)    ui->B_BuscarValor->setEnabled(false);
    if (ui->Sb_EliminarValor) ui->Sb_EliminarValor->setEnabled(false);

    const int totalWidth = count * nodeW + (count - 1) * gap;
    int startX = (viewW - totalWidth) / 2; if (startX < 20) startX = 20;

    const int centerY = viewH / 2;
    const int startY  = centerY - nodeH / 2;

    const int x = startX + index * (nodeW + gap);
    const int y = startY;

    QPen pen(Qt::red, 3);
    QBrush brush(QColor(255, 0, 0, 50));
    QGraphicsRectItem* overlay = scene->addRect(x, y, nodeW, nodeH, pen, brush);
    overlay->setZValue(12);

    QTimer* timer = new QTimer(this);
    int ticks = 0;

    connect(timer, &QTimer::timeout, this, [=]() mutable {
        if (overlay) overlay->setVisible(!overlay->isVisible());
        ++ticks;

        if (ticks >= 6) { // 3 parpadeos
            timer->stop();
            timer->deleteLater();

            if (overlay) {
                scene->removeItem(overlay);
                delete overlay;
            }

            // Eliminar por valor y redibujar
            list.remove(value);
            drawList();

            if (ui->B_IngresarValor)  ui->B_IngresarValor->setEnabled(true);
            if (ui->B_BuscarValor)    ui->B_BuscarValor->setEnabled(true);
            if (ui->Sb_EliminarValor) ui->Sb_EliminarValor->setEnabled(true);
        }
    });

    timer->start(120);
}

void MainWindow::on_Sb_EliminarValor_clicked()
{
    const int v = ui->Sb_Eliminar->value();

    if (estructuraSeleccionada == "Stack") {
        if (pila.estaVacia()) {
            QMessageBox::information(this, "Pila", "La pila está vacía.");
            return;
        }
        dibujarStack();
        animatePop_Stack();
        return;
    }

    if (estructuraSeleccionada == "Queue") {
        if (cola.estaVacia()) {
            QMessageBox::information(this, "Cola", "La cola está vacía.");
            return;
        }
        dibujarQueue();
        animarDesencolar_Cola();
        return;
    }

    if (estructuraSeleccionada == "Linked List") {
        int idx = indexOfValueInList(v);
        if (idx == -1) {
            QMessageBox::information(this, "Eliminar", "Número no existe.");
            return;
        }
        drawList();
        animateDeleteAtIndex(idx, v);
        return;
    }

    if (estructuraSeleccionada == "Double Linked List") {
        int idx = índiceDeValorEnListaDobles(v);
        if (idx == -1) {
            QMessageBox::information(this, "Eliminar", "Número no existe.");
            return;
        }
        dibujarListaDoble();
        animarEliminarEnÍndice_Doble(idx, v);
        return;
    }

    QMessageBox::information(this, "Eliminar", "Primero seleccione una lista.");
}

void MainWindow::on_B_BuscarValor_clicked()
{
    if (buscando) return;

    const int v = ui->Sb_buscar->value();

    if (estructuraSeleccionada == "Linked List") {
        drawList();
        animateSearchValue(v);
        return;
    }

    if (estructuraSeleccionada == "Double Linked List") {
        dibujarListaDoble();
        valorDeBúsquedaAnimado_Doble(v);
        return;
    }

    if (estructuraSeleccionada == "Stack") {
        dibujarStack();
        valorDeBúsquedaAnimado_Pila(ui->Sb_buscar->value());
        return;
    }
    if (estructuraSeleccionada == "Queue") {
        dibujarQueue();
        valorDeBúsquedaAnimado_Cola(ui->Sb_buscar->value());
        return;
    }

    QMessageBox::information(this, "Buscar", "Primero seleccione una lista.");
}

void MainWindow::animateSearchValue(int value)
{
    const auto values = list.toVector();
    if (values.empty()) {
        QMessageBox::information(this, "Buscar", "La lista está vacía.");
        return;
    }

    const int nodeW = 80;
    const int nodeH = 40;
    const int gap   = 60;

    const int viewW = ui->graphicsView->viewport()->width();
    const int viewH = ui->graphicsView->viewport()->height();
    const int centerY = viewH / 2;
    const int startY  = centerY - nodeH / 2;

    const int count = (int)values.size();
    const int totalWidth = count * nodeW + (count - 1) * gap;
    int startX = (viewW - totalWidth) / 2;
    if (startX < 20) startX = 20;

    if (searchCursor) {
        scene->removeItem(searchCursor);
        delete searchCursor;
        searchCursor = nullptr;
    }

    QPen pen(Qt::yellow, 3);
    QBrush brush(QColor(255, 215, 0, 40));
    searchCursor = scene->addRect(0, 0, nodeW, nodeH, pen, brush);
    searchCursor->setZValue(10);

    buscando = true;

    ui->B_BuscarValor->setEnabled(false);
    if (ui->B_IngresarValor)   ui->B_IngresarValor->setEnabled(false);
    if (ui->Sb_EliminarValor)  ui->Sb_EliminarValor->setEnabled(false);


    const int foundIdx = indexOfValueInList(value);

    int i = 0;

    if (searchTimer) {
        searchTimer->stop();
        searchTimer->deleteLater();
        searchTimer = nullptr;
    }
    searchTimer = new QTimer(this);

    connect(searchTimer, &QTimer::timeout, this, [=]() mutable {
        const int x = startX + i * (nodeW + gap);
        const int y = startY;
        searchCursor->setRect(x, y, nodeW, nodeH);

        if (i == foundIdx) {
            searchTimer->stop();

            searchCursor->setPen(QPen(Qt::green, 3));
            searchCursor->setBrush(QBrush(QColor(0, 255, 0, 40)));

            QTimer::singleShot(300, this, [=]() {
                QMessageBox::information(
                    this,
                    "Buscar",
                    QString("Valor %1 encontrado en la posición %2 (desde head, base 0).")
                        .arg(value).arg(foundIdx)
                    );

                if (searchCursor) {
                    scene->removeItem(searchCursor);
                    delete searchCursor;
                    searchCursor = nullptr;
                }
                buscando = false;

                ui->B_BuscarValor->setEnabled(true);
                if (ui->B_IngresarValor)   ui->B_IngresarValor->setEnabled(true);
                if (ui->Sb_EliminarValor)  ui->Sb_EliminarValor->setEnabled(true);

            });

            return;
        }

        i++;

        if (i >= count) {
            searchTimer->stop();

            searchCursor->setPen(QPen(Qt::red, 3));
            searchCursor->setBrush(QBrush(QColor(255, 0, 0, 40)));
            QTimer::singleShot(250, this, [=]() {
                QMessageBox::information(this, "Buscar", "Número no existe.");
                if (searchCursor) {
                    scene->removeItem(searchCursor);
                    delete searchCursor;
                    searchCursor = nullptr;
                }
                buscando = false;

                ui->B_BuscarValor->setEnabled(true);
                if (ui->B_IngresarValor)   ui->B_IngresarValor->setEnabled(true);
                if (ui->Sb_EliminarValor)  ui->Sb_EliminarValor->setEnabled(true);

            });
        }
    });

    searchTimer->start(450);
}

void MainWindow::reiniciarEstadoListaDoble()
{
    dll.limpiar();
    if (scene) scene->clear();
    if (ui->Sb_Ingresar) ui->Sb_Ingresar->setValue(0);
}

void MainWindow::dibujarListaDoble()
{
    scene->clear();

    if (estructuraSeleccionada != "Double Linked List") {
        scene->setSceneRect(0, 0,
                            ui->graphicsView->viewport()->width(),
                            ui->graphicsView->viewport()->height());
        ui->graphicsView->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
        return;
    }

    const int nodeW = 80;
    const int nodeH = 40;
    const int gap   = 70;

    const int viewW = ui->graphicsView->viewport()->width();
    const int viewH = ui->graphicsView->viewport()->height();

    const int centerY = viewH / 2;
    const int startY  = centerY - nodeH / 2;

    if (dll.estaVacia()) {
        auto *txt = scene->addText("Lista vacía (doblemente enlazada)");
        QRectF tbr = txt->boundingRect();
        txt->setPos((viewW - tbr.width())/2.0, centerY - 80);

        auto *h = scene->addText("head = nullptr");
        h->setPos((viewW - h->boundingRect().width())/2.0, centerY - 40);

        auto *t = scene->addText("tail = nullptr");
        t->setPos((viewW - t->boundingRect().width())/2.0, centerY - 20);

        scene->setSceneRect(scene->itemsBoundingRect().adjusted(-20, -20, 20, 20));
        ui->graphicsView->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
        return;
    }

    const auto values = dll.aVector();
    const int count = (int)values.size();

    const int totalWidth = count * nodeW + (count - 1) * gap;

    int startX = (viewW - totalWidth) / 2;
    if (startX < 20) startX = 20;

    QPen pen(Qt::black);
    QBrush brush(Qt::white);

    // nullptr a la IZQUIERDA de tail
    {
        int xNull = startX - gap/2;
        int yNull = startY + nodeH/2 - 10;
        scene->addRect(xNull, yNull, 30, 20, pen, QBrush(Qt::NoBrush));
        auto *nullTxt = scene->addText("∅");
        QRectF br = nullTxt->boundingRect();
        nullTxt->setPos(xNull + (30 - br.width())/2.0, yNull + (20 - br.height())/2.0);
        auto *lblNull = scene->addText("nullptr");
        lblNull->setDefaultTextColor(Qt::gray);
        lblNull->setPos(xNull - 10, yNull - 20);
        QPointF from(xNull + 30, startY + nodeH/2.0);
        QPointF to  (startX,       startY + nodeH/2.0);
        drawArrow(from, QPointF((from.x()+to.x())/2.0, from.y()));
        drawArrow(QPointF((from.x()+to.x())/2.0, from.y()), QPointF(startX, startY + nodeH/2.0));
        drawArrow(QPointF(startX, startY + nodeH/2.0), QPointF(xNull + 30, startY + nodeH/2.0));
    }

    for (int i = 0; i < count; ++i) {
        const int x = startX + i * (nodeW + gap);
        const int y = startY;

        scene->addRect(x, y, nodeW, nodeH, pen, brush);
        auto* text = scene->addText(QString::number(values[i]));
        QRectF tr = text->boundingRect();
        text->setPos(x + (nodeW - tr.width())/2.0, y + (nodeH - tr.height())/2.0);

        if (i == 0) {
            auto* lblHead = scene->addText("head");
            lblHead->setDefaultTextColor(Qt::darkGreen);
            lblHead->setPos(x, y - 30);
            drawArrow(QPointF(x + 15, y - 10), QPointF(x + 15, y));
        }
        if (i == count - 1) {
            auto* lblTail = scene->addText("tail");
            lblTail->setDefaultTextColor(Qt::darkMagenta);
            lblTail->setPos(x + nodeW - 35, y - 30);
            drawArrow(QPointF(x + nodeW - 15, y - 10), QPointF(x + nodeW - 15, y));
        }

        if (i < count - 1) {
            const int nx = startX + (i+1) * (nodeW + gap);
            const int midY = y + nodeH/2.0;

            drawArrow(QPointF(x + nodeW, midY), QPointF(nx, midY));
            drawArrow(QPointF(nx, midY - 6), QPointF(x + nodeW, midY - 6));
        }
    }

    // nullptr a la DERECHA de tail
    {
        const int xTail = startX + (count - 1) * (nodeW + gap) + nodeW;
        int xNull = xTail + gap/2;
        int yNull = startY + nodeH/2 - 10;
        scene->addRect(xNull, yNull, 30, 20, pen, QBrush(Qt::NoBrush));
        auto *nullTxt = scene->addText("∅");
        QRectF br = nullTxt->boundingRect();
        nullTxt->setPos(xNull + (30 - br.width())/2.0, yNull + (20 - br.height())/2.0);
        auto *lblNull = scene->addText("nullptr");
        lblNull->setDefaultTextColor(Qt::gray);
        lblNull->setPos(xNull - 5, yNull - 20);


        drawArrow(QPointF(xTail, startY + nodeH/2.0), QPointF(xNull, startY + nodeH/2.0));
        drawArrow(QPointF(xNull, startY + nodeH/2.0 - 6), QPointF(xTail, startY + nodeH/2.0 - 6));
    }

    // Encadre
    scene->setSceneRect(scene->itemsBoundingRect().adjusted(-20, -20, 20, 20));
    ui->graphicsView->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
}

int MainWindow::índiceDeValorEnListaDobles(int v) const
{
    const auto values = dll.aVector();
    for (int i = 0; i < (int)values.size(); ++i)
        if (values[i] == v) return i;
    return -1;
}

void MainWindow::animarEliminarEnÍndice_Doble(int index, int value)
{
    const int nodeW = 80;
    const int nodeH = 40;
    const int gap   = 70;

    const int viewW = ui->graphicsView->viewport()->width();
    const int viewH = ui->graphicsView->viewport()->height();
    const int centerY = viewH / 2;
    const int startY  = centerY - nodeH / 2;

    const auto values = dll.aVector();
    const int count = (int)values.size();

    if (index < 0 || index >= count) {
        QMessageBox::warning(this, "Eliminar", "Índice fuera de rango.");
        return;
    }

    if (ui->B_IngresarValor)  ui->B_IngresarValor->setEnabled(false);
    if (ui->B_BuscarValor)    ui->B_BuscarValor->setEnabled(false);
    if (ui->Sb_EliminarValor) ui->Sb_EliminarValor->setEnabled(false);

    const int totalWidth = count * nodeW + (count - 1) * gap;
    int startX = (viewW - totalWidth) / 2; if (startX < 20) startX = 20;

    const int x = startX + index * (nodeW + gap);
    const int y = startY;

    QPen pen(Qt::red, 3);
    QBrush brush(QColor(255, 0, 0, 50));
    auto* overlay = scene->addRect(x, y, nodeW, nodeH, pen, brush);
    overlay->setZValue(12);

    QTimer* timer = new QTimer(this);
    int ticks = 0;

    connect(timer, &QTimer::timeout, this, [=]() mutable {
        if (overlay) overlay->setVisible(!overlay->isVisible());
        if (++ticks >= 6) { // 3 parpadeos
            timer->stop();
            timer->deleteLater();

            if (overlay) {
                scene->removeItem(overlay);
                delete overlay;
            }

            // Eliminar y redibujar
            dll.eliminarPorValor(value);
            dibujarListaDoble();

            if (ui->B_IngresarValor)  ui->B_IngresarValor->setEnabled(true);
            if (ui->B_BuscarValor)    ui->B_BuscarValor->setEnabled(true);
            if (ui->Sb_EliminarValor) ui->Sb_EliminarValor->setEnabled(true);
        }
    });

    timer->start(120);
}


void MainWindow::valorDeBúsquedaAnimado_Doble(int value)
{
    const auto values = dll.aVector();
    if (values.empty()) {
        QMessageBox::information(this, "Buscar", "La lista está vacía.");
        return;
    }

    const int nodeW = 80;
    const int nodeH = 40;
    const int gap   = 70;

    const int viewW = ui->graphicsView->viewport()->width();
    const int viewH = ui->graphicsView->viewport()->height();
    const int centerY = viewH / 2;
    const int startY  = centerY - nodeH / 2;

    const int count = (int)values.size();
    const int totalWidth = count * nodeW + (count - 1) * gap;
    int startX = (viewW - totalWidth) / 2;
    if (startX < 20) startX = 20;

    if (searchCursor) { scene->removeItem(searchCursor); delete searchCursor; searchCursor = nullptr; }
    searchCursor = scene->addRect(0, 0, nodeW, nodeH, QPen(Qt::yellow, 3), QBrush(QColor(255, 215, 0, 40)));
    searchCursor->setZValue(12);

    buscando = true;

    if (ui->B_BuscarValor)     ui->B_BuscarValor->setEnabled(false);
    if (ui->B_IngresarValor)   ui->B_IngresarValor->setEnabled(false);
    if (ui->Sb_EliminarValor)  ui->Sb_EliminarValor->setEnabled(false);

    const int foundIdx = índiceDeValorEnListaDobles(value);
    int i = 0;

    if (searchTimer) { searchTimer->stop(); searchTimer->deleteLater(); }
    searchTimer = new QTimer(this);

    connect(searchTimer, &QTimer::timeout, this, [=]() mutable {
        const int x = startX + i * (nodeW + gap);
        const int y = startY;
        searchCursor->setRect(x, y, nodeW, nodeH);

        if (i == foundIdx) {
            searchTimer->stop();
            searchCursor->setPen(QPen(Qt::green, 3));
            searchCursor->setBrush(QBrush(QColor(0, 255, 0, 40)));

            QTimer::singleShot(300, this, [=]() {
                QMessageBox::information(this, "Buscar",
                                         QString("Valor %1 encontrado en la posición %2 (desde head, base 0).")
                                             .arg(value).arg(foundIdx));

                if (searchCursor) { scene->removeItem(searchCursor); delete searchCursor; searchCursor = nullptr; }
                buscando = false;

                if (ui->B_BuscarValor)     ui->B_BuscarValor->setEnabled(true);
                if (ui->B_IngresarValor)   ui->B_IngresarValor->setEnabled(true);
                if (ui->Sb_EliminarValor)  ui->Sb_EliminarValor->setEnabled(true);
            });
            return;
        }

        ++i;
        if (i >= count) {
            searchTimer->stop();
            searchCursor->setPen(QPen(Qt::red, 3));
            searchCursor->setBrush(QBrush(QColor(255, 0, 0, 40)));

            QTimer::singleShot(250, this, [=]() {
                QMessageBox::information(this, "Buscar", "Número no existe.");
                if (searchCursor) { scene->removeItem(searchCursor); delete searchCursor; searchCursor = nullptr; }
                buscando = false;

                if (ui->B_BuscarValor)     ui->B_BuscarValor->setEnabled(true);
                if (ui->B_IngresarValor)   ui->B_IngresarValor->setEnabled(true);
                if (ui->Sb_EliminarValor)  ui->Sb_EliminarValor->setEnabled(true);
            });
        }
    });

    searchTimer->start(220);
}


void MainWindow::restablecerEstadoPila()
{
    pila.limpiar();
    if (scene) scene->clear();
    if (ui->Sb_Ingresar) ui->Sb_Ingresar->setValue(0);
}

void MainWindow::dibujarStack()
{
    scene->clear();

    if (estructuraSeleccionada != "Stack") {
        scene->setSceneRect(0,0, ui->graphicsView->viewport()->width(),
                            ui->graphicsView->viewport()->height());
        ui->graphicsView->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
        return;
    }

    const int nodeW = 100;
    const int nodeH = 40;
    const int gap   = 25;

    const int viewW = ui->graphicsView->viewport()->width();
    const int viewH = ui->graphicsView->viewport()->height();

    const auto values = pila.aVector();
    const int count = (int)values.size();

    const int totalH = count * nodeH + (count ? (count - 1) * gap : 0);

    // Centrados
    int startX = (viewW - nodeW) / 2; if (startX < 20) startX = 20;
    int startY = (viewH - totalH) / 2; if (startY < 20) startY = 20;

    QPen pen(Qt::black);
    QBrush brush(Qt::white);

    if (pila.estaVacia()) {
        auto *txt = scene->addText("Pila vacía");
        QRectF tr = txt->boundingRect();
        txt->setPos((viewW - tr.width())/2.0, startY - 40);

        auto *topNull = scene->addText("top = nullptr");
        topNull->setPos((viewW - topNull->boundingRect().width())/2.0, startY - 15);

        scene->setSceneRect(scene->itemsBoundingRect().adjusted(-20,-20,20,20));
        ui->graphicsView->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
        return;
    }

    for (int i = 0; i < count; ++i) {
        int x = startX;
        int y = startY + i * (nodeH + gap);

        scene->addRect(x, y, nodeW, nodeH, pen, brush);

        auto *text = scene->addText(QString::number(values[i]));
        QRectF tr = text->boundingRect();
        text->setPos(x + (nodeW - tr.width())/2.0, y + (nodeH - tr.height())/2.0);

        if (i == 0) {
            auto *lblTop = scene->addText("top");
            lblTop->setDefaultTextColor(Qt::darkGreen);
            lblTop->setPos(x + nodeW + 10, y + (nodeH/2) - 10);
            drawArrow(QPointF(x + nodeW + 5, y + nodeH/2), QPointF(x + nodeW, y + nodeH/2));
        }

        if (i < count - 1) {
            drawArrow(QPointF(x + nodeW/2, y + nodeH),
                      QPointF(x + nodeW/2, y + nodeH + gap));
        } else {
            int yNull = y + nodeH + gap/2;
            int xNull = startX + nodeW/2 - 15;
            scene->addRect(xNull, yNull, 30, 20, pen, QBrush(Qt::NoBrush));
            auto *nullTxt = scene->addText("∅");
            QRectF br = nullTxt->boundingRect();
            nullTxt->setPos(xNull + (30 - br.width())/2.0, yNull + (20 - br.height())/2.0);

            auto *lblNull = scene->addText("nullptr");
            lblNull->setDefaultTextColor(Qt::gray);
            lblNull->setPos(xNull - 15, yNull + 22);

            drawArrow(QPointF(x + nodeW/2, y + nodeH),
                      QPointF(xNull + 15, yNull));
        }
    }

    scene->setSceneRect(scene->itemsBoundingRect().adjusted(-20,-20,20,20));
    ui->graphicsView->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
}

void MainWindow::animatePop_Stack()
{
    if (pila.tamano() == 0) {
        QMessageBox::information(this, "Pila", "La pila está vacía.");
        return;
    }

    const int nodeW = 100, nodeH = 40, gap = 25;
    const int viewW = ui->graphicsView->viewport()->width();
    const int viewH = ui->graphicsView->viewport()->height();

    auto values = pila.aVector();
    const int count = (int)values.size();
    const int totalH = count * nodeH + (count ? (count - 1) * gap : 0);
    int startX = (viewW - nodeW) / 2; if (startX < 20) startX = 20;
    int startY = (viewH - totalH) / 2; if (startY < 20) startY = 20;

    int x = startX, y = startY;

    if (ui->B_IngresarValor)  ui->B_IngresarValor->setEnabled(false);
    if (ui->B_BuscarValor)    ui->B_BuscarValor->setEnabled(false);
    if (ui->Sb_EliminarValor) ui->Sb_EliminarValor->setEnabled(false);

    QPen pen(Qt::red, 3);
    QBrush brush(QColor(255, 0, 0, 50));
    auto *overlay = scene->addRect(x, y, nodeW, nodeH, pen, brush);
    overlay->setZValue(12);

    QTimer* t = new QTimer(this);
    int ticks = 0;

    connect(t, &QTimer::timeout, this, [=]() mutable {
        if (overlay) overlay->setVisible(!overlay->isVisible());
        if (++ticks >= 6) {
            t->stop(); t->deleteLater();

            if (overlay) { scene->removeItem(overlay); delete overlay; }

            int popped = 0;
            pila.desapilar(popped);
            dibujarStack();

            if (ui->B_IngresarValor)  ui->B_IngresarValor->setEnabled(true);
            if (ui->B_BuscarValor)    ui->B_BuscarValor->setEnabled(true);
            if (ui->Sb_EliminarValor) ui->Sb_EliminarValor->setEnabled(true);
        }
    });

    t->start(120);
}


int MainWindow::índiceDeValorEnPila(int v) const
{
    const auto vals = pila.aVector();
    for (int i = 0; i < (int)vals.size(); ++i)
        if (vals[i] == v) return i;
    return -1;
}

void MainWindow::valorDeBúsquedaAnimado_Pila(int value)
{
    const auto vals = pila.aVector();
    if (vals.empty()) {
        QMessageBox::information(this, "Buscar", "La pila está vacía.");
        return;
    }

    const int nodeW = 100, nodeH = 40, gap = 25;
    const int viewW = ui->graphicsView->viewport()->width();
    const int viewH = ui->graphicsView->viewport()->height();

    const int count = (int)vals.size();
    const int totalH = count * nodeH + (count - 1) * gap;
    int startX = (viewW - nodeW) / 2; if (startX < 20) startX = 20;
    int startY = (viewH - totalH) / 2; if (startY < 20) startY = 20;

    if (searchCursor) { scene->removeItem(searchCursor); delete searchCursor; searchCursor = nullptr; }
    searchCursor = scene->addRect(0, 0, nodeW, nodeH, QPen(Qt::yellow,3), QBrush(QColor(255,215,0,40)));
    searchCursor->setZValue(12);

    buscando = true;
    if (ui->B_BuscarValor) ui->B_BuscarValor->setEnabled(false);
    if (ui->B_IngresarValor)   ui->B_IngresarValor->setEnabled(false);
    if (ui->Sb_EliminarValor)  ui->Sb_EliminarValor->setEnabled(false);

    const int foundIdx = índiceDeValorEnPila(value);
    int i = 0;

    if (searchTimer) { searchTimer->stop(); searchTimer->deleteLater(); }
    searchTimer = new QTimer(this);

    connect(searchTimer, &QTimer::timeout, this, [=]() mutable {
        int x = startX;
        int y = startY + i * (nodeH + gap);
        searchCursor->setRect(x, y, nodeW, nodeH);

        if (i == foundIdx) {
            searchTimer->stop();
            searchCursor->setPen(QPen(Qt::green,3));
            searchCursor->setBrush(QBrush(QColor(0,255,0,40)));

            QTimer::singleShot(300, this, [=]() {
                QMessageBox::information(this, "Buscar",
                                         QString("Valor %1 encontrado a %2 desde la cima (base 0).").arg(value).arg(foundIdx));
                if (searchCursor) { scene->removeItem(searchCursor); delete searchCursor; searchCursor=nullptr; }
                buscando=false;

                if (ui->B_BuscarValor)     ui->B_BuscarValor->setEnabled(true);
                if (ui->B_IngresarValor)   ui->B_IngresarValor->setEnabled(true);
                if (ui->Sb_EliminarValor)  ui->Sb_EliminarValor->setEnabled(true);
            });
            return;
        }

        ++i;
        if (i >= count) {
            searchTimer->stop();
            searchCursor->setPen(QPen(Qt::red,3));
            searchCursor->setBrush(QBrush(QColor(255,0,0,40)));
            QTimer::singleShot(250, this, [=]() {
                QMessageBox::information(this, "Buscar", "Número no existe.");
                if (searchCursor) { scene->removeItem(searchCursor); delete searchCursor; searchCursor=nullptr; }
                buscando=false;

                if (ui->B_BuscarValor)     ui->B_BuscarValor->setEnabled(true);
                if (ui->B_IngresarValor)   ui->B_IngresarValor->setEnabled(true);
                if (ui->Sb_EliminarValor)  ui->Sb_EliminarValor->setEnabled(true);
            });
        }
    });

    searchTimer->start(220);
}


void MainWindow::restablecerEstadoDeCola()
{
    cola.limpiar();
    if (scene) scene->clear();
    if (ui->Sb_Ingresar) ui->Sb_Ingresar->setValue(0);
}

int MainWindow::índiceDeValorEnCola(int v) const
{
    const auto vals = cola.aVector();
    for (int i = 0; i < (int)vals.size(); ++i)
        if (vals[i] == v) return i;
    return -1;
}


void MainWindow::animarDesencolar_Cola()
{
    if (cola.tamano() == 0) {
        QMessageBox::information(this, "Cola", "La cola está vacía.");
        return;
    }

    const int nodeW = 80;
    const int nodeH = 40;
    const int gap   = 60;

    const int viewW = ui->graphicsView->viewport()->width();
    const int viewH = ui->graphicsView->viewport()->height();
    const int centerY = viewH / 2;
    const int startY  = centerY - nodeH / 2;

    auto values = cola.aVector(); // front -> rear
    const int count = (int)values.size();
    const int totalWidth = count * nodeW + (count - 1) * gap;

    int startX = (viewW - totalWidth) / 2; if (startX < 20) startX = 20;

    int x = startX, y = startY; // frente en (startX, startY)

    if (ui->B_IngresarValor)  ui->B_IngresarValor->setEnabled(false);
    if (ui->B_BuscarValor)    ui->B_BuscarValor->setEnabled(false);
    if (ui->Sb_EliminarValor) ui->Sb_EliminarValor->setEnabled(false);

    QPen pen(Qt::red, 3);
    QBrush brush(QColor(255, 0, 0, 50));
    auto* overlay = scene->addRect(x, y, nodeW, nodeH, pen, brush);
    overlay->setZValue(12);

    QTimer* t = new QTimer(this);
    int ticks = 0;
    connect(t, &QTimer::timeout, this, [=]() mutable {
        if (overlay) overlay->setVisible(!overlay->isVisible());
        if (++ticks >= 6) {
            t->stop(); t->deleteLater();

            if (overlay) { scene->removeItem(overlay); delete overlay; }

            int out = 0;
            cola.desencolar(out);
            dibujarQueue();

            if (ui->B_IngresarValor)  ui->B_IngresarValor->setEnabled(true);
            if (ui->B_BuscarValor)    ui->B_BuscarValor->setEnabled(true);
            if (ui->Sb_EliminarValor) ui->Sb_EliminarValor->setEnabled(true);
        }
    });
    t->start(120);
}

void MainWindow::valorDeBúsquedaAnimado_Cola(int value)
{
    const auto values = cola.aVector();
    if (values.empty()) {
        QMessageBox::information(this, "Buscar", "La cola está vacía.");
        return;
    }

    const int nodeW = 80, nodeH = 40, gap = 60;
    const int viewW = ui->graphicsView->viewport()->width();
    const int viewH = ui->graphicsView->viewport()->height();
    const int centerY = viewH / 2;
    const int startY  = centerY - nodeH / 2;

    const int count = (int)values.size();
    const int totalWidth = count * nodeW + (count - 1) * gap;
    int startX = (viewW - totalWidth) / 2; if (startX < 20) startX = 20;


    if (searchCursor) { scene->removeItem(searchCursor); delete searchCursor; searchCursor = nullptr; }
    searchCursor = scene->addRect(0, 0, nodeW, nodeH, QPen(Qt::yellow, 3), QBrush(QColor(255, 215, 0, 40)));
    searchCursor->setZValue(12);

    buscando = true;
    if (ui->B_BuscarValor)     ui->B_BuscarValor->setEnabled(false);
    if (ui->B_IngresarValor)   ui->B_IngresarValor->setEnabled(false);
    if (ui->Sb_EliminarValor)  ui->Sb_EliminarValor->setEnabled(false);

    const int foundIdx = índiceDeValorEnCola(value);
    int i = 0;

    if (searchTimer) { searchTimer->stop(); searchTimer->deleteLater(); }
    searchTimer = new QTimer(this);

    connect(searchTimer, &QTimer::timeout, this, [=]() mutable {
        int x = startX + i * (nodeW + gap);
        int y = startY;
        searchCursor->setRect(x, y, nodeW, nodeH);

        if (i == foundIdx) {
            searchTimer->stop();
            searchCursor->setPen(QPen(Qt::green, 3));
            searchCursor->setBrush(QBrush(QColor(0, 255, 0, 40)));

            QTimer::singleShot(300, this, [=]() {
                QMessageBox::information(this, "Buscar",
                                         QString("Valor %1 encontrado en la posición %2 desde el frente (base 0).")
                                             .arg(value).arg(foundIdx));
                if (searchCursor) { scene->removeItem(searchCursor); delete searchCursor; searchCursor=nullptr; }
                buscando=false;

                if (ui->B_BuscarValor)     ui->B_BuscarValor->setEnabled(true);
                if (ui->B_IngresarValor)   ui->B_IngresarValor->setEnabled(true);
                if (ui->Sb_EliminarValor)  ui->Sb_EliminarValor->setEnabled(true);
            });
            return;
        }

        ++i;
        if (i >= count) {
            searchTimer->stop();
            searchCursor->setPen(QPen(Qt::red, 3));
            searchCursor->setBrush(QBrush(QColor(255, 0, 0, 40)));
            QTimer::singleShot(250, this, [=]() {
                QMessageBox::information(this, "Buscar", "Número no existe.");

                if (searchCursor) { scene->removeItem(searchCursor); delete searchCursor; searchCursor=nullptr; }
                buscando=false;

                if (ui->B_BuscarValor)     ui->B_BuscarValor->setEnabled(true);
                if (ui->B_IngresarValor)   ui->B_IngresarValor->setEnabled(true);
                if (ui->Sb_EliminarValor)  ui->Sb_EliminarValor->setEnabled(true);


            });
        }
    });

    searchTimer->start(220);
}

void MainWindow::dibujarQueue()
{
    scene->clear();

    if (estructuraSeleccionada != "Queue") {
        scene->setSceneRect(0,0,
                            ui->graphicsView->viewport()->width(),
                            ui->graphicsView->viewport()->height());
        ui->graphicsView->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
        return;
    }

    const int nodeW = 80, nodeH = 40, gap = 60;
    const int viewW = ui->graphicsView->viewport()->width();
    const int viewH = ui->graphicsView->viewport()->height();

    const int centerY = viewH / 2;
    const int startY  = centerY - nodeH / 2;

    if (cola.estaVacia()) {
        auto *txt = scene->addText("Cola vacía");
        QRectF tbr = txt->boundingRect();
        txt->setPos((viewW - tbr.width())/2.0, centerY - 80);

        auto *r = scene->addText("rear  = nullptr");
        r->setPos((viewW - r->boundingRect().width())/2.0, centerY - 40);

        scene->setSceneRect(scene->itemsBoundingRect().adjusted(-20,-20,20,20));
        ui->graphicsView->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
        return;
    }

    auto values = cola.aVector(); // front -> rear
    int count = (int)values.size();

    int totalWidth = count * nodeW + (count - 1) * gap;
    int startX = (viewW - totalWidth) / 2; if (startX < 20) startX = 20;

    QPen pen(Qt::black);
    QBrush brush(Qt::white);


    for (int i = 0; i < count; ++i) {
        int x = startX + i * (nodeW + gap);
        int y = startY;

        scene->addRect(x, y, nodeW, nodeH, pen, brush);
        auto *text = scene->addText(QString::number(values[i]));
        QRectF tr = text->boundingRect();
        text->setPos(x + (nodeW - tr.width())/2.0, y + (nodeH - tr.height())/2.0);

        if (i == 0) {
            auto *lblFront = scene->addText("front");
            lblFront->setDefaultTextColor(Qt::darkGreen);
            lblFront->setPos(x, y - 30);
            drawArrow(QPointF(x + 15, y - 10), QPointF(x + 15, y));
        }
        if (i == count - 1) {
            auto *lblRear = scene->addText("rear");
            lblRear->setDefaultTextColor(Qt::darkMagenta);
            lblRear->setPos(x + nodeW - 30, y - 30);
            drawArrow(QPointF(x + nodeW - 15, y - 10), QPointF(x + nodeW - 15, y));
        }

        if (i < count - 1) {
            drawArrow(QPointF(x + nodeW, y + nodeH/2.0),
                      QPointF(x + nodeW + gap/2.0, y + nodeH/2.0));
        }
    }

    // nullptr a la derecha de rear
    {
        int xRearEnd = startX + (count - 1) * (nodeW + gap) + nodeW;
        int xNull = xRearEnd + gap/2;
        int yNull = startY + nodeH/2 - 10;
        scene->addRect(xNull, yNull, 30, 20, pen, QBrush(Qt::NoBrush));
        auto *nullTxt = scene->addText("∅");
        QRectF br = nullTxt->boundingRect();
        nullTxt->setPos(xNull + (30 - br.width())/2.0, yNull + (20 - br.height())/2.0);
        auto *lblNull = scene->addText("nullptr");
        lblNull->setDefaultTextColor(Qt::gray);
        lblNull->setPos(xNull - 5, yNull - 20);

        drawArrow(QPointF(xRearEnd, startY + nodeH/2.0),
                  QPointF(xNull,    startY + nodeH/2.0));
    }

    scene->setSceneRect(scene->itemsBoundingRect().adjusted(-20,-20,20,20));
    ui->graphicsView->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
}

void MainWindow::on_B_Abrir_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(
        this,
        "Abrir archivo",
        "Estructuras/",
        "Texto (*.txt);;Todos los archivos (*.*)"
        );

    if (fileName.isEmpty()) {
        QMessageBox::information(this, "Abrir archivo", "No se seleccionó ningún archivo.");
        return;
    }
    if (estructuraSeleccionada == "AVL") {
        reiniciarEstadoAVL();
    } else if (estructuraSeleccionada == "BST") {
        reiniciarEstadoBST();
    }
    if (!cargarEstructuraDesdeTxt(fileName)) {
        QMessageBox::warning(this, "Abrir", "No se pudo cargar el archivo o el formato es inválido.");
        return;

    }

    ui->Sw_Menu->setCurrentIndex(1);

    QMessageBox::information(this, "Abrir", "Archivo cargado:\n" + fileName);
}


void MainWindow::on_B_Guardar_clicked()
{
    if (estructuraSeleccionada.isEmpty()) {
        QMessageBox::information(this, "Guardar", "Primero seleccione una estructura.");
        return;
    }
    if (guardarRapidoSiPosible()) {
        QMessageBox::information(this, "Guardar", "Cambios guardados correctamente.");
        return;
    }

    guardarComo();
}

bool MainWindow::guardarEstructuraATxt(const QString& fileName)
{
    const QString tipo = estructuraActualComoTipo();
    const QVector<int> vals = valoresDeEstructuraActual();

    if (vals.isEmpty()) {
        auto r = QMessageBox::question(
            this,
            "Guardar",
            "Está a punto de guardar una estructura VACÍA.\n¿Desea continuar?",
            QMessageBox::Yes | QMessageBox::No
            );
        if (r == QMessageBox::No) return false;
    }

    QFile f(fileName);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text)) return false;
    QTextStream out(&f);
    out.setEncoding(QStringConverter::Utf8);

    out << "TYPE=" << tipo << "\n";
    out << "VALUES=";
    for (int i = 0; i < vals.size(); ++i) {
        if (i) out << ' ';
        out << vals[i];
    }
    out << "\n";
    f.close();

    return true;
}

QString MainWindow::estructuraActualComoTipo() const
{
    return estructuraSeleccionada;
}


QVector<int> MainWindow::valoresDeEstructuraActual() const
{
    QVector<int> v;
    if (estructuraSeleccionada == "Linked List") {
        for (int x : list.toVector()) v.push_back(x);
    } else if (estructuraSeleccionada == "Double Linked List") {
        for (int x : dll.aVector()) v.push_back(x);
    } else if (estructuraSeleccionada == "Stack") {
        for (int x : pila.aVector()) v.push_back(x); // top -> base
    } else if (estructuraSeleccionada == "Queue") {
        for (int x : cola.aVector()) v.push_back(x); // front -> rear
    } else if (estructuraSeleccionada == "BST") {

        recolectarBSTPreorden(bst.raiz(), v);
    } else if (estructuraSeleccionada == "AVL") {
        recolectarAVLPreorden(avl.raiz(), v);
    }

    return v;
}

bool MainWindow::cargarEstructuraDesdeTxt(const QString& fileName)
{
    QFile f(fileName);
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) return false;
    QTextStream in(&f);
    in.setEncoding(QStringConverter::Utf8);

    QString tipo;
    QVector<int> vals;

    while (!in.atEnd()) {
        const QString line = in.readLine().trimmed();
        if (line.startsWith("TYPE=")) {
            tipo = line.mid(5).trimmed();
        } else if (line.startsWith("VALUES=")) {
            const QString nums = line.mid(7).trimmed();
            const auto toks = nums.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
            for (const QString& tok : toks) {
                bool ok = false; int v = tok.toInt(&ok);
                if (ok) vals.push_back(v);
            }
        }
    }
    f.close();

    if (tipo.isEmpty()) return false;

    cargarValoresEnEstructura(tipo, vals);
    aplicarSeleccionYRedibujar(tipo);

    ultimaRutaPorTipo[tipo] = fileName;

    return true;
}

void MainWindow::cargarValoresEnEstructura(const QString& tipo, const QVector<int>& vals)
{
    // Limpia todas para evitar residuos
    list.clear();
    dll.limpiar();
    pila.limpiar();
    cola.limpiar();
    bst.limpiar();
    if (scene) scene->clear();

    if (tipo == "Linked List") {
        for (int v : vals) list.append(v);
    } else if (tipo == "Double Linked List") {
        for (int v : vals) dll.insertarAlFinal(v);
    } else if (tipo == "Stack") {
        for (int i = vals.size() - 1; i >= 0; --i) pila.apilar(vals[i]);
    } else if (tipo == "Queue") {
        for (int v : vals) cola.encolar(v);
    } else if (tipo == "BST") {
        for (int v : vals) bst.insertar(v);   // reconstruye el mismo árbol (preorden)
    }else if (tipo == "AVL") {
        for (int v : vals) avl.insertar(v);
    }

}

void MainWindow::aplicarSeleccionYRedibujar(const QString& tipo)
{
    // Reflejar selección confirmada
    estructuraSeleccionada = tipo;
    ui->Lb_Estructura->setText(tipo);

    // Sincronizar el combo
    int idx = ui->Cb_Estructura->findText(tipo);
    if (idx >= 0) ui->Cb_Estructura->setCurrentIndex(idx);

    if (tipo == "BST")                  ui->stackedWidget->setCurrentIndex(2);
    else if (tipo == "AVL")             ui->stackedWidget->setCurrentIndex(3);
    else                                ui->stackedWidget->setCurrentIndex(1);

    //  Redibujar en el graphicsView
    if (tipo == "Linked List")          drawList();
    else if (tipo == "Double Linked List") dibujarListaDoble();
    else if (tipo == "Stack")           dibujarStack();
    else if (tipo == "Queue")           dibujarQueue();
    else if (tipo == "BST")                 dibujarBST();
    else if (tipo == "AVL")                 dibujarAVL();

    else if (scene) {
        scene->clear();
        scene->setSceneRect(0,0,
                            ui->graphicsView->viewport()->width(),
                            ui->graphicsView->viewport()->height());
        ui->graphicsView->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
    }
}

bool MainWindow::guardarRapidoSiPosible()
{
    const QString tipo = estructuraActualComoTipo();
    if (tipo.isEmpty()) return false;

    if (!ultimaRutaPorTipo.contains(tipo)) return false;
    const QString fileName = ultimaRutaPorTipo.value(tipo);
    if (fileName.isEmpty()) return false;

    // Guardar directamente (sobrescribe)
    return guardarEstructuraATxt(fileName);
}

void MainWindow::guardarComo()
{
    const QString tipo = estructuraActualComoTipo();
    if (tipo.isEmpty()) return;

    QDir().mkpath("Estructuras");

    QString fnameBase = tipo;
    QString sugerido;
    {
        // Si ya tuvimos una vez, sugerimos esa misma ruta; si no, una por defecto
        const QString anterior = ultimaRutaPorTipo.value(tipo);
        if (!anterior.isEmpty()) {
            sugerido = anterior;
        } else {
            QString base = fnameBase;
            base.replace(' ', '_');
            sugerido = "Estructuras/" + base + ".txt";
        }
    }

    QString fileName = QFileDialog::getSaveFileName(
        this,
        "Guardar estructura",
        sugerido,
        "Texto (*.txt);;Todos los archivos (*.*)"
        );
    if (fileName.isEmpty()) return;

    if (!guardarEstructuraATxt(fileName)) {
        QMessageBox::warning(this, "Guardar", "No se pudo guardar el archivo.");
        return;
    }

    ultimaRutaPorTipo[tipo] = fileName;
    QMessageBox::information(this, "Guardar", "Archivo guardado:\n" + fileName);
}


QString MainWindow::datosEstructuraActual() const
{
    QString out;

    if (estructuraSeleccionada.isEmpty()) {
        return "No hay estructura seleccionada.\n"
               "Seleccione una estructura y vuelva a intentarlo.";
    }

    // Linked List (head -> tail)
    if (estructuraSeleccionada == "Linked List") {
        const auto v = list.toVector();
        out += "Estructura: Linked List\n";
        out += QString("Tamaño actual: %1 nodos\n").arg((int)v.size());
        if (!v.empty()) {
            out += QString("Head: %1\n").arg(v.front());
            out += QString("Tail: %1\n").arg(v.back());
        } else {
            out += "Head = nullptr\nTail = nullptr\n";
        }
        out += "\nElementos (head → tail):\n";
        for (int i = 0; i < (int)v.size(); ++i)
            out += QString("  [%1] %2\n").arg(i).arg(v[i]);
        return out;
    }

    // Double Linked List (head -> tail)
    if (estructuraSeleccionada == "Double Linked List") {
        const auto v = dll.aVector();
        out += "Estructura: Double Linked List\n";
        out += QString("Tamaño actual: %1 nodos\n").arg((int)v.size());
        if (!v.empty()) {
            out += QString("Head: %1\n").arg(v.front());
            out += QString("Tail: %1\n").arg(v.back());
        } else {
            out += "Head = nullptr\nTail = nullptr\n";
        }
        out += "\nElementos (head → tail):\n";
        for (int i = 0; i < (int)v.size(); ++i)
            out += QString("  [%1] %2\n").arg(i).arg(v[i]);
        return out;
    }

    // Stack (top -> base)
    if (estructuraSeleccionada == "Stack") {
        const auto v = pila.aVector(); // top -> base
        out += "Estructura: Stack (Pila)\n";
        out += QString("Tamaño actual: %1 nodos\n").arg((int)v.size());
        if (!v.empty()) {
            out += QString("Top: %1\n").arg(v.front());
            out += QString("Base: %1\n").arg(v.back());
        } else {
            out += "Top = nullptr\n";
        }
        out += "\nElementos (top → base):\n";
        for (int i = 0; i < (int)v.size(); ++i)
            out += QString("  [%1] %2\n").arg(i).arg(v[i]);
        return out;
    }

    // Queue (front -> rear)
    if (estructuraSeleccionada == "Queue") {
        const auto v = cola.aVector(); // front -> rear
        out += "Estructura: Queue (Cola)\n";
        out += QString("Tamaño actual: %1 nodos\n").arg((int)v.size());
        if (!v.empty()) {
            out += QString("Front: %1\n").arg(v.front());
            out += QString("Rear:  %1\n").arg(v.back());
        } else {
            out += "Front = nullptr\nRear = nullptr\n";
        }
        out += "\nElementos (front → rear):\n";
        for (int i = 0; i < (int)v.size(); ++i)
            out += QString("  [%1] %2\n").arg(i).arg(v[i]);
        return out;
    }

    // En datosEstructuraActual()
    if (estructuraSeleccionada == "BST") {
        QVector<int> pre;
        recolectarBSTPreorden(bst.raiz(), pre);
        out += "Estructura: BST\n";
        out += QString("Tamaño actual: %1 nodos\n").arg(pre.size());
        if (pre.isEmpty()) out += "Raiz = nullptr\n";
        else               out += QString("Raiz: %1\n").arg(pre[0]);
        out += "\nPreorden (para reconstrucción):\n";
        for (int i = 0; i < pre.size(); ++i)
            out += QString("  [%1] %2\n").arg(i).arg(pre[i]);
        return out;
    }

    if (estructuraSeleccionada == "AVL") {
        QVector<int> pre;
        recolectarAVLPreorden(avl.raiz(), pre);
        out += "Estructura: AVL\n";
        out += QString("Tamaño actual: %1 nodos\n").arg(pre.size());
        if (pre.isEmpty()) out += "Raiz = nullptr\n";
        else               out += QString("Raiz: %1\n").arg(pre[0]);
        out += "\nPreorden (para reconstrucción):\n";
        for (int i = 0; i < pre.size(); ++i)
            out += QString("  [%1] %2\n").arg(i).arg(pre[i]);
        return out;
    }


    // Por si agregas más estructuras en el futuro
    out += "Estructura no soportada todavía.\n";
    return out;
}


void MainWindow::on_B_VerDatos_clicked()
{
    if (estructuraSeleccionada.isEmpty()) {
        QMessageBox::information(this, "Ver datos", "Primero seleccione una estructura.");
        return;
    }

    // === Diálogo ===
    QDialog dlg(this);
    dlg.setWindowTitle("Datos de la estructura actual");
    dlg.setModal(true);

    auto *vbox = new QVBoxLayout(&dlg);

    // Título
    auto *lbl = new QLabel(QString("Estructura: %1").arg(estructuraSeleccionada));
    QFont f = lbl->font(); f.setBold(true);
    lbl->setFont(f);
    vbox->addWidget(lbl);

    // Texto de datos
    auto *te = new QTextEdit(&dlg);
    te->setReadOnly(true);
    te->setFont(QFont("Consolas", 10));

    auto refrescarTexto = [this, te]() {
        te->setPlainText(datosEstructuraActual());
        te->moveCursor(QTextCursor::Start);
    };
    refrescarTexto();
    vbox->addWidget(te);

    // Controles de edición
    auto *frm = new QWidget(&dlg);
    auto *grid = new QGridLayout(frm);

    auto *lblVal = new QLabel("Valor:");
    auto *sbVal  = new QSpinBox();
    sbVal->setRange(-999999, 999999);

    // Para listas: insertar en posición
    auto *lblModo = new QLabel("Insertar:");
    auto *cbModo  = new QComboBox();
    cbModo->addItem("Al final / por defecto");
    cbModo->addItem("Por posición");

    auto *lblPos  = new QLabel("Posición:");
    auto *sbPos   = new QSpinBox();
    sbPos->setRange(0, 100000);
    sbPos->setEnabled(false);

    // Mostrar/ocultar controles de modo/pos según estructura
    const bool esLista = (estructuraSeleccionada == "Linked List" ||
                          estructuraSeleccionada == "Double Linked List");

    lblModo->setVisible(esLista);
    cbModo->setVisible(esLista);
    lblPos->setVisible(esLista);
    sbPos->setVisible(esLista);

    // Habilitar posición solo si eligen "Por posición"
    connect(cbModo, &QComboBox::currentTextChanged, &dlg, [=](const QString &t){
        sbPos->setEnabled(t == "Por posición");
    });

    int row = 0;
    grid->addWidget(lblVal, row, 0);
    grid->addWidget(sbVal, row, 1);
    row++;

    grid->addWidget(lblModo, row, 0);
    grid->addWidget(cbModo, row, 1);
    row++;

    grid->addWidget(lblPos, row, 0);
    grid->addWidget(sbPos, row, 1);
    row++;

    vbox->addWidget(frm);

    // Botones de acción
    auto *hbtns = new QHBoxLayout();
    auto *btnInsertar = new QPushButton("Insertar");
    auto *btnEliminar = new QPushButton("Eliminar");
    auto *btnCerrar   = new QPushButton("Cerrar");
    hbtns->addStretch();
    hbtns->addWidget(btnInsertar);
    hbtns->addWidget(btnEliminar);
    hbtns->addWidget(btnCerrar);
    vbox->addLayout(hbtns);

    connect(btnCerrar, &QPushButton::clicked, &dlg, &QDialog::accept);

    // === Acciones ===
    auto redibujar = [this]() {
        if (estructuraSeleccionada == "Linked List")          drawList();
        else if (estructuraSeleccionada == "Double Linked List") dibujarListaDoble();
        else if (estructuraSeleccionada == "Stack")           dibujarStack();
        else if (estructuraSeleccionada == "Queue")           dibujarQueue();
    };

    // Insertar
    connect(btnInsertar, &QPushButton::clicked, &dlg, [=]() {
        const int val = sbVal->value();

        if (estructuraSeleccionada == "Linked List") {
            if (cbModo->currentText() == "Por posición") {
                int idx = sbPos->value();
                if (!list.insertAt(idx, val)) {
                    //  QMessageBox::warning(&dlag, "Insertar", "Índice inválido para Linked List.");
                    return;
                }
            } else {
                list.append(val);
            }
        }
        else if (estructuraSeleccionada == "Double Linked List") {
            if (cbModo->currentText() == "Por posición") {
                int idx = sbPos->value();
                if (!dll.insertarEnPosicion(idx, val)) {  // asegúrate de tener este método
                    // QMessageBox::warning(&dlg, "Insertar", "Índice inválido para Double Linked List.");
                    return;
                }
            } else {
                dll.insertarAlFinal(val);
            }
        }
        else if (estructuraSeleccionada == "Stack") {
            pila.apilar(val);
        }
        else if (estructuraSeleccionada == "Queue") {
            cola.encolar(val);
        }
        redibujar();
        refrescarTexto();
    });

    // Eliminar
    connect(btnEliminar, &QPushButton::clicked, &dlg, [=]() {
        if (estructuraSeleccionada == "Linked List") {
            int val = sbVal->value();
            bool existed = list.remove(val);  // tu remove(valor) que borra la 1ª ocurrencia
            if (!existed) {
                //QMessageBox::information(&dlg, "Eliminar", "Valor no encontrado en Linked List.");
                return;
            }
        }
        else if (estructuraSeleccionada == "Double Linked List") {
            int val = sbVal->value();
            bool ok = dll.eliminarPorValor(val);
            if (!ok) {
                // QMessageBox::information(&dlg, "Eliminar", "Valor no encontrado en Double Linked List.");
                return;
            }
        }
        else if (estructuraSeleccionada == "Stack") {
            int out = 0;
            if (!pila.desapilar(out)) {
                // QMessageBox::information(&dlg, "Eliminar", "La pila está vacía (no se puede desapilar).");
                return;
            }
        }
        else if (estructuraSeleccionada == "Queue") {
            int out = 0;
            if (!cola.desencolar(out)) {
                // QMessageBox::information(&dlg, "Eliminar", "La cola está vacía (no se puede desencolar).");
                return;
            }
        }
        redibujar();
        refrescarTexto();
    });

    // Inicializar límites de posición según tamaño actual (si es lista)
    if (esLista) {
        int n = (estructuraSeleccionada == "Linked List")
                    ? (int)list.toVector().size()
                    : (int)dll.aVector().size();
        sbPos->setRange(0, n);  // insertar en n == al final
        sbPos->setValue(n);     // por defecto, final
    }

    dlg.resize(560, 520);
    dlg.exec();
}


void MainWindow::on_B_AddArbol_clicked()
{
    if (estructuraSeleccionada != "BST") {
        QMessageBox::information(this, "BST", "Seleccione 'BST' en el combo primero.");
        return;
    }
    const int valor = ui->Sb_AddArbol->value();

    // Evitar insertar duplicados
    if (bst.buscar(valor)) {
        QMessageBox::warning(this, "BST", "Ese valor ya existe.");
        return;
    }

    ui->B_AddArbol->setEnabled(false);
    ui->B_EliminarArbol->setEnabled(false);
    ui->B_BuscarArbol->setEnabled(false);
    ui->B_ConvertirAVL->setEnabled(false);

    // Si el árbol está vacío, insertar directamente
    if (!bst.raiz()) {
        bst.insertar(valor);

        dibujarBST();
        ui->B_AddArbol->setEnabled(true);
        ui->B_EliminarArbol->setEnabled(true);
        ui->B_BuscarArbol->setEnabled(true);
        ui->B_ConvertirAVL->setEnabled(true);
        return;
    }

    // Obtener camino de recorrido
    QVector<ArbolBST::Nodo*> camino;
    ArbolBST::Nodo* actual = bst.raiz();
    while (actual) {
        camino.append(actual);
        if (valor < actual->clave)
            actual = actual->izquierdo;
        else
            actual = actual->derecho;
    }

    // Reorganizar posiciones y preparar animación
    QHash<ArbolBST::Nodo*, QPointF> posiciones;
    QHash<ArbolBST::Nodo*, int> mapaProfundidad, mapaAltura, mapaBalance;
    int xContador = 0;
    organizarBST(bst.raiz(), 0, xContador, posiciones, mapaProfundidad, mapaAltura, mapaBalance);

    scene->clear();
    dibujarBST();

    const int anchoNodo = 72;
    const int altoNodo = 50;

    QTimer* timer = new QTimer(this);
    int i = 0;
    QGraphicsRectItem* cursor = nullptr;

    connect(timer, &QTimer::timeout, this, [=]() mutable {
        if (cursor) {
            scene->removeItem(cursor);
            delete cursor;
            cursor = nullptr;
        }

        if (i < camino.size()) {
            ArbolBST::Nodo* n = camino[i];
            QPointF pos = posiciones[n];
            QPen pen(Qt::yellow, 3);
            QBrush brush(QColor(255, 255, 0, 60));
            cursor = scene->addRect(pos.x(), pos.y(), anchoNodo, altoNodo, pen, brush);
            cursor->setZValue(20);
            ++i;
        } else {
            timer->stop();
            if (cursor) {
                scene->removeItem(cursor);
                delete cursor;
            }

            // Paso final: insertar y redibujar
            bst.insertar(valor);
            actualizarRecorridosBST();
            dibujarBST();
            ui->B_AddArbol->setEnabled(true);
            ui->B_EliminarArbol->setEnabled(true);
            ui->B_BuscarArbol->setEnabled(true);
            ui->B_ConvertirAVL->setEnabled(true);
        }
    });

    timer->start(500); // Tiempo entre nodos recorridos
        //actualizarRecorridosBST();
}


void MainWindow::dibujarBST()
{
    scene->clear();

    ArbolBST::Nodo* raiz = bst.raiz();
    if (!raiz) {
        const int viewW = ui->graphicsView->viewport()->width();
        const int viewH = ui->graphicsView->viewport()->height();

        auto *txt = scene->addText("Árbol vacío", QFont("Arial Black", 7, QFont::Normal));
        txt->setDefaultTextColor(Qt::black);

        QRectF br = txt->boundingRect();
        txt->setPos((viewW - br.width()) / 2.0, (viewH - br.height()) / 2.0);

        scene->setSceneRect(scene->itemsBoundingRect().adjusted(-20, -20, 20, 20));
        ui->graphicsView->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
        return;
    }

    // Mapas auxiliares
    QHash<ArbolBST::Nodo*, QPointF> posiciones;
    QHash<ArbolBST::Nodo*, int>     mapaProfundidad;
    QHash<ArbolBST::Nodo*, int>     mapaAltura;
    QHash<ArbolBST::Nodo*, int>     mapaBalance;

    int xContador = 0;
    organizarBST(raiz, 0, xContador, posiciones, mapaProfundidad, mapaAltura, mapaBalance);

    const int anchoNodo = 72;
    const int altoNodo  = 50;

    // Aristas
    for (auto it = posiciones.begin(); it != posiciones.end(); ++it) {
        ArbolBST::Nodo* n = it.key();
        const QPointF p = it.value();
        const QPointF c1(p.x() + anchoNodo / 2.0, p.y() + altoNodo / 2.0);

        if (n->izquierdo) {
            const QPointF q = posiciones[n->izquierdo];
            const QPointF c2(q.x() + anchoNodo / 2.0, q.y() + altoNodo / 2.0);
            scene->addLine(QLineF(c1, c2), QPen(Qt::black, 2));
        }
        if (n->derecho) {
            const QPointF q = posiciones[n->derecho];
            const QPointF c2(q.x() + anchoNodo / 2.0, q.y() + altoNodo / 2.0);
            scene->addLine(QLineF(c1, c2), QPen(Qt::black, 2));
        }
    }

    // Nodos
    for (auto it = posiciones.begin(); it != posiciones.end(); ++it) {
        ArbolBST::Nodo* n = it.key();
        const QPointF p = it.value();

        QGraphicsRectItem* rect = scene->addRect(QRectF(p.x(), p.y(), anchoNodo, altoNodo),
                                                 QPen(Qt::black, 2), QBrush(Qt::white));

        QGraphicsTextItem* txt = scene->addText(QString::number(n->clave), QFont("Arial", 12, QFont::Bold));
        QRectF br = txt->boundingRect();
        txt->setPos(p.x() + (anchoNodo - br.width()) / 2.0,
                    p.y() + (altoNodo  - br.height()) / 2.0);

        // Metadatos adicionales
        const int altura      = mapaAltura.value(n, -1);
        const int profundidad = mapaProfundidad.value(n, -1);
        const int balance     = mapaBalance.value(n, 0);
        const bool esHoja     = (!n->izquierdo && !n->derecho);
        const bool esRaiz     = (n == raiz);
        const QString hijoIzq = (n->izquierdo) ? QString::number(n->izquierdo->clave) : "∅";
        const QString hijoDer = (n->derecho)  ? QString::number(n->derecho->clave)  : "∅";

        QString tooltip;
        tooltip += "Nodo: " + QString::number(n->clave) + "\n";
        tooltip += "Altura: " + QString::number(altura) + "\n";
        tooltip += "Profundidad: " + QString::number(profundidad) + "\n";
        tooltip += "Balance: " + QString::number(balance) + "\n";
        tooltip += "Es hoja?: " + QString(esHoja ? "Sí" : "No") + "\n";
        tooltip += "Es raíz?: " + QString(esRaiz ? "Sí" : "No") + "\n";
        tooltip += "Hijo izquierdo: " + hijoIzq + "\n";
        tooltip += "Hijo derecho: " + hijoDer;

        rect->setToolTip(tooltip);
        txt->setToolTip(tooltip);

        // Indicadores visuales
        const int hIzq = ArbolBST::alturaNodo(n->izquierdo);
        const int hDer = ArbolBST::alturaNodo(n->derecho);
        const int bf   = hIzq - hDer;
        dibujarIndicadoresBalance(p, anchoNodo, altoNodo, hIzq, hDer, bf, esRaiz);
    }

    scene->setSceneRect(scene->itemsBoundingRect().adjusted(-28, -28, 28, 28));
    ui->graphicsView->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
}

void MainWindow::organizarBST(ArbolBST::Nodo* n, int profundidad, int& xContador,
                              QHash<ArbolBST::Nodo*, QPointF>& posiciones,
                              QHash<ArbolBST::Nodo*, int>& mapaProfundidad,
                              QHash<ArbolBST::Nodo*, int>& mapaAltura,
                              QHash<ArbolBST::Nodo*, int>& mapaBalance)
{
    if (!n) return;

    // Constantes de layout
    const int anchoNodo   = 72;
    const int margenIzq   = 40;   // margen de inicio X
    const int gapXCol     = 42;   // separación entre “columnas” de in-orden
    const int margenSup   = 30;   // margen superior Y
    const int gapNivelY   = 86;   // separación vertical entre niveles

    // Izquierdo
    organizarBST(n->izquierdo, profundidad + 1, xContador,
                 posiciones, mapaProfundidad, mapaAltura, mapaBalance);

    // Posición del actual según contador de columnas (in-orden)
    const int x = margenIzq + xContador * (anchoNodo + gapXCol);
    const int y = margenSup + profundidad * gapNivelY;
    posiciones[n] = QPointF(x, y);
    mapaProfundidad[n] = profundidad;

    // Avanza columna
    ++xContador;

    // Derecho
    organizarBST(n->derecho, profundidad + 1, xContador,
                 posiciones, mapaProfundidad, mapaAltura, mapaBalance);

    // Metadatos (post-orden): alturas y balance
    const int hIzq = ArbolBST::alturaNodo(n->izquierdo);
    const int hDer = ArbolBST::alturaNodo(n->derecho);
    const int h    = 1 + std::max(hIzq, hDer);
    n->altura = h;

    mapaAltura[n]  = h;
    mapaBalance[n] = hIzq - hDer;
}

void MainWindow::dibujarFlecha(const QPointF& a, const QPointF& b)
{
    scene->addLine(QLineF(a, b), QPen(Qt::black, 2));

    // cabeza de flecha pequeña
    const double ang = std::atan2(b.y()-a.y(), b.x()-a.x());
    const double L = 10.0;
    QPointF p1 = b + QPointF(-L*std::cos(ang - M_PI/6), -L*std::sin(ang - M_PI/6));
    QPointF p2 = b + QPointF(-L*std::cos(ang + M_PI/6), -L*std::sin(ang + M_PI/6));
    QPolygonF tri; tri << b << p1 << p2;
    scene->addPolygon(tri, QPen(Qt::black, 2), QBrush(Qt::black));
}



void MainWindow::dibujarIndicadoresBalance(const QPointF& pNodo,
                                           int anchoNodo, int altoNodo,
                                           int hIzq, int hDer, int bf,
                                           bool esRaiz)
{
    // Solo raíz
    if (esRaiz) {
        const int xCentro = pNodo.x() + anchoNodo/2;
        const int yTop = pNodo.y() - 8;

        auto *lbl = scene->addText("Raiz", QFont("Arial", 9, QFont::Bold));
        lbl->setDefaultTextColor(Qt::darkGreen);
        lbl->setPos(xCentro - 16, yTop - 25);

        // flecha hacia el nodo
        QPointF a(xCentro, yTop - 6);
        QPointF b(xCentro, pNodo.y());
        dibujarFlecha(a, b);
    }

    // Mostrar altura y balance
    QString texto = QString("h=%1  bf=%2").arg(1 + std::max(hIzq, hDer)).arg(bf);
    auto *txtInfo = scene->addText(texto, QFont("Arial", 8));
    txtInfo->setDefaultTextColor(Qt::darkGray);
    txtInfo->setPos(pNodo.x() + anchoNodo + 10, pNodo.y() + altoNodo/2 - 6);
}

bool MainWindow::bstTieneDatos() const
{
    return bst.raiz() != nullptr;
}

void MainWindow::reiniciarEstadoBST()
{
    bst.limpiar();     // borra todos los nodos
    dibujarBST();      // mostrará "Árbol vacío"
    if (ui->Sb_AddArbol) ui->Sb_AddArbol->setValue(0);
}

void MainWindow::recolectarBSTPreorden(ArbolBST::Nodo* n, QVector<int>& out) const
{
    if (!n) return;
    out.push_back(n->clave);
    recolectarBSTPreorden(n->izquierdo, out);
    recolectarBSTPreorden(n->derecho, out);
}

void MainWindow::on_B_EliminarArbol_clicked()
{
    if (estructuraSeleccionada != "BST") {
        QMessageBox::information(this, "BST", "Seleccione 'BST' en el combo primero.");
        return;
    }
    //Sb_EliminarBST
    const int valor = ui->Sb_EliminarArbol->value();

    if (!bst.raiz()) {
        QMessageBox::information(this, "BST", "El árbol está vacío.");
        return;
    }

    animarEliminacionNodoBST(valor);  // ← solo llamamos la animación aquí
    // actualizarRecorridosBST();
}


void MainWindow::animarEliminacionNodoBST(int valor)
{
    if (!bst.raiz()) {
        QMessageBox::information(this, "BST", "El árbol está vacío.");
        return;
    }

    //  Bloquear botones durante animación
    ui->B_EliminarArbol->setEnabled(false);
    ui->B_AddArbol->setEnabled(false);
    ui->B_BuscarArbol->setEnabled(false);
    ui->B_ConvertirAVL->setEnabled(false);

    ArbolBST::Nodo* raiz = bst.raiz();

    QHash<ArbolBST::Nodo*, QPointF> posiciones;
    QHash<ArbolBST::Nodo*, int> mapaProfundidad, mapaAltura, mapaBalance;
    int xContador = 0;
    organizarBST(raiz, 0, xContador, posiciones, mapaProfundidad, mapaAltura, mapaBalance);

    QVector<ArbolBST::Nodo*> camino;
    ArbolBST::Nodo* actual = raiz;
    while (actual) {
        camino.append(actual);
        if (valor == actual->clave) break;
        else if (valor < actual->clave) actual = actual->izquierdo;
        else actual = actual->derecho;
    }

    if (camino.isEmpty() || camino.last()->clave != valor) {
        QMessageBox::information(this, "BST", "El valor no existe en el árbol.");
        ui->B_EliminarArbol->setEnabled(true);
        ui->B_AddArbol->setEnabled(true);
        ui->B_BuscarArbol->setEnabled(true);
        ui->B_ConvertirAVL->setEnabled(true);
        return;
    }

    scene->clear();
    dibujarBST();

    const int anchoNodo = 72;
    const int altoNodo = 50;

    QTimer* timer = new QTimer(this);
    int i = 0;
    QGraphicsRectItem* cursor = nullptr;

    connect(timer, &QTimer::timeout, this, [=]() mutable {
        if (cursor) { scene->removeItem(cursor); delete cursor; cursor = nullptr; }

        if (i < camino.size()) {
            ArbolBST::Nodo* n = camino[i];
            QPointF pos = posiciones[n];
            QPen pen(Qt::yellow, 3);
            QBrush brush(QColor(255, 255, 0, 60));
            cursor = scene->addRect(pos.x(), pos.y(), anchoNodo, altoNodo, pen, brush);
            cursor->setZValue(20);
            ++i;
        } else {
            timer->stop();
            if (cursor) { scene->removeItem(cursor); delete cursor; cursor = nullptr; }

            ArbolBST::Nodo* nodoAEliminar = camino.last();
            QPointF posNodo = posiciones[nodoAEliminar];

            auto* rojoFade = scene->addRect(posNodo.x(), posNodo.y(), anchoNodo, altoNodo,
                                            QPen(Qt::red, 3), QBrush(QColor(255, 0, 0, 200)));
            rojoFade->setZValue(21);

            ArbolBST::Nodo* sucesor = nullptr;
            if (nodoAEliminar->izquierdo && nodoAEliminar->derecho) {
                ArbolBST::Nodo* m = nodoAEliminar->derecho;
                while (m && m->izquierdo) m = m->izquierdo;
                sucesor = m;
            }

            if (sucesor && posiciones.contains(sucesor)) {
                QPointF posSuc = posiciones[sucesor];
                QPointF posDestino = posNodo;

                QPen trayPen(Qt::darkBlue, 2, Qt::DashLine);
                auto* trayecto = scene->addLine(QLineF(
                                                    posSuc.x() + anchoNodo / 2.0, posSuc.y() + altoNodo / 2.0,
                                                    posDestino.x() + anchoNodo / 2.0, posDestino.y() + altoNodo / 2.0
                                                    ), trayPen);
                trayecto->setZValue(10);

                QGraphicsRectItem* nodoMovil = scene->addRect(
                    QRectF(posSuc.x(), posSuc.y(), anchoNodo, altoNodo),
                    QPen(Qt::blue, 3), QBrush(QColor(100, 100, 255, 80))
                    );
                nodoMovil->setZValue(22);

                QGraphicsTextItem* textoMovil = scene->addText(QString::number(sucesor->clave), QFont("Arial", 12, QFont::Bold));
                QRectF br = textoMovil->boundingRect();
                textoMovil->setPos(posSuc.x() + (anchoNodo - br.width()) / 2.0,
                                   posSuc.y() + (altoNodo - br.height()) / 2.0);
                textoMovil->setDefaultTextColor(Qt::blue);
                textoMovil->setZValue(23);

                const int pasos = 30;
                const int intervalo = 30;
                int pasoActual = 0;
                QPointF delta = (posDestino - posSuc) / pasos;

                QTimer* animTimer = new QTimer(this);
                connect(animTimer, &QTimer::timeout, this, [=]() mutable {
                    if (pasoActual >= pasos) {
                        animTimer->stop(); animTimer->deleteLater();
                        scene->removeItem(nodoMovil); delete nodoMovil;
                        scene->removeItem(textoMovil); delete textoMovil;
                        scene->removeItem(rojoFade); delete rojoFade;
                        scene->removeItem(trayecto); delete trayecto;
                        bst.eliminar(valor);
                        actualizarRecorridosBST();
                        dibujarBST();
                        ui->B_EliminarArbol->setEnabled(true);
                        ui->B_AddArbol->setEnabled(true);
                        ui->B_BuscarArbol->setEnabled(true);
                        ui->B_ConvertirAVL->setEnabled(true);
                        return;
                    }
                    nodoMovil->moveBy(delta.x(), delta.y());
                    textoMovil->moveBy(delta.x(), delta.y());
                    int opacidad = 200 - pasoActual * (200 / pasos);
                    rojoFade->setBrush(QBrush(QColor(255, 0, 0, std::max(opacidad, 0))));
                    ++pasoActual;
                });
                animTimer->start(intervalo);
            } else {
                // Predecesor directo (un hijo) o sin hijos
                ArbolBST::Nodo* hijo = nullptr;
                if (nodoAEliminar->izquierdo && !nodoAEliminar->derecho)
                    hijo = nodoAEliminar->izquierdo;
                else if (!nodoAEliminar->izquierdo && nodoAEliminar->derecho)
                    hijo = nodoAEliminar->derecho;

                if (hijo && posiciones.contains(hijo)) {
                    QPointF posHijo = posiciones[hijo];
                    QPointF posDestino = posNodo;

                    QPen trayPen(Qt::darkGreen, 2, Qt::DashLine);
                    auto* trayecto = scene->addLine(QLineF(
                                                        posHijo.x() + anchoNodo / 2.0, posHijo.y() + altoNodo / 2.0,
                                                        posDestino.x() + anchoNodo / 2.0, posDestino.y() + altoNodo / 2.0
                                                        ), trayPen);
                    trayecto->setZValue(10);

                    QGraphicsRectItem* nodoMovil = scene->addRect(
                        QRectF(posHijo.x(), posHijo.y(), anchoNodo, altoNodo),
                        QPen(Qt::darkGreen, 3), QBrush(QColor(0, 200, 0, 80))
                        );
                    nodoMovil->setZValue(22);

                    QGraphicsTextItem* textoMovil = scene->addText(QString::number(hijo->clave), QFont("Arial", 12, QFont::Bold));
                    QRectF br = textoMovil->boundingRect();
                    textoMovil->setPos(posHijo.x() + (anchoNodo - br.width()) / 2.0,
                                       posHijo.y() + (altoNodo - br.height()) / 2.0);
                    textoMovil->setDefaultTextColor(Qt::darkGreen);
                    textoMovil->setZValue(23);

                    const int pasos = 30;
                    const int intervalo = 30;
                    int pasoActual = 0;
                    QPointF delta = (posDestino - posHijo) / pasos;

                    QTimer* animTimer = new QTimer(this);
                    connect(animTimer, &QTimer::timeout, this, [=]() mutable {
                        if (pasoActual >= pasos) {
                            animTimer->stop(); animTimer->deleteLater();
                            scene->removeItem(nodoMovil); delete nodoMovil;
                            scene->removeItem(textoMovil); delete textoMovil;
                            scene->removeItem(rojoFade); delete rojoFade;
                            scene->removeItem(trayecto); delete trayecto;
                            bst.eliminar(valor);
                            actualizarRecorridosBST();
                            dibujarBST();
                            ui->B_EliminarArbol->setEnabled(true);
                            ui->B_AddArbol->setEnabled(true);
                            ui->B_BuscarArbol->setEnabled(true);
                            ui->B_ConvertirAVL->setEnabled(true);
                            return;
                        }
                        nodoMovil->moveBy(delta.x(), delta.y());
                        textoMovil->moveBy(delta.x(), delta.y());
                        int opacidad = 200 - pasoActual * (200 / pasos);
                        rojoFade->setBrush(QBrush(QColor(255, 0, 0, std::max(opacidad, 0))));
                        ++pasoActual;
                    });
                    animTimer->start(intervalo);
                } else {
                    // Sin hijos → solo fade-out
                    const int pasos = 30;
                    const int intervalo = 30;
                    int pasoActual = 0;
                    QTimer* fadeTimer = new QTimer(this);
                    connect(fadeTimer, &QTimer::timeout, this, [=]() mutable {
                        if (pasoActual >= pasos) {
                            fadeTimer->stop(); fadeTimer->deleteLater();
                            scene->removeItem(rojoFade); delete rojoFade;
                            bst.eliminar(valor);
                            actualizarRecorridosBST();
                            dibujarBST();
                            ui->B_EliminarArbol->setEnabled(true);
                            ui->B_AddArbol->setEnabled(true);
                            ui->B_BuscarArbol->setEnabled(true);
                            ui->B_ConvertirAVL->setEnabled(true);
                            return;
                        }
                        int opacidad = 200 - pasoActual * (200 / pasos);
                        rojoFade->setBrush(QBrush(QColor(255, 0, 0, std::max(opacidad, 0))));
                        ++pasoActual;
                    });
                    fadeTimer->start(intervalo);
                }
            }
        }
    });

    timer->start(500);
}

void MainWindow::on_B_BuscarArbol_clicked()
{

    if (estructuraSeleccionada != "BST") {
        QMessageBox::information(this, "BST", "Seleccione 'BST' en el combo primero.");
        return;
    }
    //Sb_BuscarArbol
    const int valor = ui->Sb_BuscarArbol->value();

    if (!bst.raiz()) {
        QMessageBox::information(this, "BST", "El árbol está vacío.");
        return;
    }

    //  Bloquear botones durante animación
    ui->B_BuscarArbol->setEnabled(false);
    ui->B_AddArbol->setEnabled(false);
    ui->B_EliminarArbol->setEnabled(false);
    ui->B_ConvertirAVL->setEnabled(false);

    // Redibujar árbol y obtener posiciones
    scene->clear();
    dibujarBST();

    QHash<ArbolBST::Nodo*, QPointF> posiciones;
    QHash<ArbolBST::Nodo*, int> mapaProfundidad, mapaAltura, mapaBalance;
    int xContador = 0;
    organizarBST(bst.raiz(), 0, xContador, posiciones, mapaProfundidad, mapaAltura, mapaBalance);

    const int anchoNodo = 72;
    const int altoNodo = 50;

    // Preparar animación
    QGraphicsRectItem* cursor = nullptr;
    ArbolBST::Nodo* actual = bst.raiz();

    QTimer* timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [=]() mutable {
        if (cursor) { scene->removeItem(cursor); delete cursor; cursor = nullptr; }

        if (!actual) {
            //  No encontrado
            QMessageBox::information(this, "Buscar", "Valor no encontrado.");
            ui->B_BuscarArbol->setEnabled(true);
            ui->B_AddArbol->setEnabled(true);
            ui->B_EliminarArbol->setEnabled(true);
            ui->B_ConvertirAVL->setEnabled(true);
            timer->stop();
            timer->deleteLater();
            return;
        }

        QPointF pos = posiciones[actual];
        cursor = scene->addRect(pos.x(), pos.y(), anchoNodo, altoNodo,
                                QPen(Qt::yellow, 3), QBrush(QColor(255, 255, 0, 60)));
        cursor->setZValue(20);

        if (valor == actual->clave) {
            //  Encontrado
            cursor->setPen(QPen(Qt::green, 3));
            cursor->setBrush(QBrush(QColor(0, 255, 0, 80)));

            QTimer::singleShot(300, this, [=]() {
                QMessageBox::information(this, "Buscar",
                                         QString("Valor %1 encontrado en el árbol.").arg(valor));
                if (cursor) { scene->removeItem(cursor); delete cursor; }
                ui->B_BuscarArbol->setEnabled(true);
                ui->B_AddArbol->setEnabled(true);
                ui->B_EliminarArbol->setEnabled(true);
                ui->B_ConvertirAVL->setEnabled(true);
            });

            timer->stop();
            timer->deleteLater();
            return;
        }

        // Avanzar al siguiente nodo
        actual = (valor < actual->clave) ? actual->izquierdo : actual->derecho;

    });

    timer->start(500); // tiempo entre pasos
}


void MainWindow::actualizarRecorridosBST()
{
    QString texto;
    texto += "InOrden: " + bst.recorridoInOrden() + "\n";
    texto += "PreOrden: " + bst.recorridoPreOrden() + "\n";
    texto += "PostOrden: " + bst.recorridoPostOrden();

    ui->Te_RecoridosBST->setPlainText(texto);
    // Establecer tamaño de fuente más pequeño
    QFont fuente;
    fuente.setPointSize(9);  // puedes probar con 8, 9, 10
    ui->Te_RecoridosBST->setFont(fuente);
}



void MainWindow::dibujarAVL()
{
    scene->clear();

    ArbolAVL::Nodo* raiz = avl.raiz();
    if (!raiz) {
        const int viewW = ui->graphicsView->viewport()->width();
        const int viewH = ui->graphicsView->viewport()->height();

        auto *txt = scene->addText("Árbol vacío", QFont("Arial Black", 7, QFont::Normal));
        txt->setDefaultTextColor(Qt::black);
        QRectF br = txt->boundingRect();
        txt->setPos((viewW - br.width()) / 2.0, (viewH - br.height()) / 2.0);

        scene->setSceneRect(scene->itemsBoundingRect().adjusted(-20, -20, 20, 20));
        ui->graphicsView->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
        return;
    }

    // Mapas auxiliares (posiciones y metadatos)
    QHash<ArbolAVL::Nodo*, QPointF> posiciones;
    QHash<ArbolAVL::Nodo*, int>     mapaProfundidad;
    QHash<ArbolAVL::Nodo*, int>     mapaAltura;
    QHash<ArbolAVL::Nodo*, int>     mapaBalance;

    int xContador = 0;
    organizarAVL(raiz, 0, xContador, posiciones, mapaProfundidad, mapaAltura, mapaBalance);

    const int anchoNodo = 72;
    const int altoNodo  = 50;

    // Aristas
    for (auto it = posiciones.begin(); it != posiciones.end(); ++it) {
        ArbolAVL::Nodo* n = it.key();
        const QPointF p = it.value();
        const QPointF c1(p.x() + anchoNodo / 2.0, p.y() + altoNodo / 2.0);

        if (n->izquierdo) {
            const QPointF q = posiciones.value(n->izquierdo);
            const QPointF c2(q.x() + anchoNodo / 2.0, q.y() + altoNodo / 2.0);
            scene->addLine(QLineF(c1, c2), QPen(Qt::black, 2));
        }
        if (n->derecho) {
            const QPointF q = posiciones.value(n->derecho);
            const QPointF c2(q.x() + anchoNodo / 2.0, q.y() + altoNodo / 2.0);
            scene->addLine(QLineF(c1, c2), QPen(Qt::black, 2));
        }
    }

    // Nodos (rectángulos + texto + tooltips + indicadores)
    for (auto it = posiciones.begin(); it != posiciones.end(); ++it) {
        ArbolAVL::Nodo* n = it.key();
        const QPointF p = it.value();

        QGraphicsRectItem* rect = scene->addRect(QRectF(p.x(), p.y(), anchoNodo, altoNodo),
                                                 QPen(Qt::black, 2), QBrush(Qt::white));

        QGraphicsTextItem* txt = scene->addText(QString::number(n->clave), QFont("Arial", 12, QFont::Bold));
        QRectF br = txt->boundingRect();
        txt->setPos(p.x() + (anchoNodo - br.width()) / 2.0,
                    p.y() + (altoNodo  - br.height()) / 2.0);

        // Metadatos
        const int altura      = mapaAltura.value(n, -1);
        const int profundidad = mapaProfundidad.value(n, -1);
        const int balance     = mapaBalance.value(n, 0);
        const bool esHoja     = (!n->izquierdo && !n->derecho);
        const bool esRaiz     = (n == raiz);
        const QString hijoIzq = (n->izquierdo) ? QString::number(n->izquierdo->clave) : "∅";
        const QString hijoDer = (n->derecho)  ? QString::number(n->derecho->clave)  : "∅";

        QString tooltip;
        tooltip += "Nodo: " + QString::number(n->clave) + "\n";
        tooltip += "Altura: " + QString::number(altura) + "\n";
        tooltip += "Profundidad: " + QString::number(profundidad) + "\n";
        tooltip += "Balance: " + QString::number(balance) + "\n";
        tooltip += "Es hoja?: " + QString(esHoja ? "Sí" : "No") + "\n";
        tooltip += "Es raíz?: " + QString(esRaiz ? "Sí" : "No") + "\n";
        tooltip += "Hijo izquierdo: " + hijoIzq + "\n";
        tooltip += "Hijo derecho: " + hijoDer;

        rect->setToolTip(tooltip);
        txt->setToolTip(tooltip);

        // Indicadores (reusa tu misma función)
        const int hIzq = (n->izquierdo ? n->izquierdo->altura : 0);
        const int hDer = (n->derecho  ? n->derecho->altura  : 0);
        const int bf   = hIzq - hDer;
        dibujarIndicadoresBalance(p, anchoNodo, altoNodo, hIzq, hDer, bf, esRaiz);
    }

    scene->setSceneRect(scene->itemsBoundingRect().adjusted(-28, -28, 28, 28));
    ui->graphicsView->fitInView(scene->sceneRect(), Qt::KeepAspectRatio);
}

void MainWindow::organizarAVL(ArbolAVL::Nodo* n, int profundidad, int& xContador,
                              QHash<ArbolAVL::Nodo*, QPointF>& posiciones,
                              QHash<ArbolAVL::Nodo*, int>& mapaProfundidad,
                              QHash<ArbolAVL::Nodo*, int>& mapaAltura,
                              QHash<ArbolAVL::Nodo*, int>& mapaBalance)
{
    if (!n) return;

    const int anchoNodo   = 72;
    const int margenIzq   = 40;
    const int gapXCol     = 42;
    const int margenSup   = 30;
    const int gapNivelY   = 86;

    // Izquierdo
    organizarAVL(n->izquierdo, profundidad + 1, xContador,
                 posiciones, mapaProfundidad, mapaAltura, mapaBalance);

    // Posición según columna in-orden
    const int x = margenIzq + xContador * (anchoNodo + gapXCol);
    const int y = margenSup + profundidad * gapNivelY;
    posiciones[n]        = QPointF(x, y);
    mapaProfundidad[n]   = profundidad;

    // Avanza columna
    ++xContador;

    // Derecho
    organizarAVL(n->derecho, profundidad + 1, xContador,
                 posiciones, mapaProfundidad, mapaAltura, mapaBalance);

    // Metadatos (post-orden): altura y balance
    const int hIzq = (n->izquierdo ? n->izquierdo->altura : 0);
    const int hDer = (n->derecho  ? n->derecho->altura  : 0);
    const int h    = 1 + std::max(hIzq, hDer);
    n->altura = h; // mantener coherencia visual

    mapaAltura[n]  = h;
    mapaBalance[n] = hIzq - hDer;
}

void MainWindow::on_B_ADDAVL_clicked()
{
    if (estructuraSeleccionada != "AVL") {
        QMessageBox::information(this, "AVL", "Seleccione 'AVL' en el combo primero.");
        return;
    }

    const int valor = ui->Sb_AddAVL->value();

    // Evitar duplicados
    if (avl.buscar(valor)) {
        QMessageBox::warning(this, "AVL", "Ese valor ya existe.");
        return;
    }

    // Deshabilitar botones mientras corre la animación
    ui->B_ADDAVL->setEnabled(false);
    ui->B_EliminarAvl->setEnabled(false);
     ui->B_BuscarAvl->setEnabled(false);
       ui->B_ConvertirBST->setEnabled(false);

    // Si el árbol está vacío, insertar y dibujar
    if (!avl.raiz()) {
        avl.insertar(valor);
        dibujarAVL();
        ui->B_ADDAVL->setEnabled(true);
        ui->B_EliminarAvl->setEnabled(true);
         ui->B_BuscarAvl->setEnabled(true);
          ui->B_ConvertirBST->setEnabled(true);
        return;
    }

    // Camino de recorrido (antes de insertar)
    QVector<ArbolAVL::Nodo*> camino;
    ArbolAVL::Nodo* actual = avl.raiz();
    while (actual) {
        camino.append(actual);
        actual = (valor < actual->clave) ? actual->izquierdo : actual->derecho;
    }

    // Posiciones actuales y metadatos
    QHash<ArbolAVL::Nodo*, QPointF> posiciones;
    QHash<ArbolAVL::Nodo*, int>     mapaProfundidad;
    QHash<ArbolAVL::Nodo*, int>     mapaAltura;
    QHash<ArbolAVL::Nodo*, int>     mapaBalance;

    int xContador = 0;
    organizarAVL(avl.raiz(), 0, xContador, posiciones, mapaProfundidad, mapaAltura, mapaBalance);

    scene->clear();
    dibujarAVL();

    const int anchoNodo = 72;
    const int altoNodo  = 50;

    QTimer* timer = new QTimer(this);
    int i = 0;
    QGraphicsRectItem* cursor = nullptr;

    connect(timer, &QTimer::timeout, this, [=]() mutable {
        if (cursor) {
            scene->removeItem(cursor);
            delete cursor;
            cursor = nullptr;
        }

        if (i < camino.size()) {
            ArbolAVL::Nodo* n = camino[i];
            QPointF pos = posiciones.value(n);
            QPen pen(Qt::yellow, 3);
            QBrush brush(QColor(255, 255, 0, 60));
            cursor = scene->addRect(QRectF(pos.x(), pos.y(), anchoNodo, altoNodo), pen, brush);
            cursor->setZValue(20);
            ++i;
        } else {
            timer->stop();
            if (cursor) {
                scene->removeItem(cursor);
                delete cursor;
            }

            // Insertar, balancear y redibujar
            avl.insertar(valor);
            dibujarAVL();

            ui->B_ADDAVL->setEnabled(true);
            ui->B_EliminarAvl->setEnabled(true);
             ui->B_BuscarAvl->setEnabled(true);
              ui->B_ConvertirBST->setEnabled(true);
        }
    });

    timer->start(500);
}

void MainWindow::recolectarAVLPreorden(ArbolAVL::Nodo* nodo, QVector<int>& v) const {
    if (!nodo) return;
    v.push_back(nodo->clave);
    recolectarAVLPreorden(nodo->izquierdo, v);
    recolectarAVLPreorden(nodo->derecho, v);
}


void MainWindow::reiniciarEstadoAVL()
{
    avl = ArbolAVL();  // Reinicia la estructura completamente
    if (scene) scene->clear();
}

bool MainWindow::avlTieneDatos() const
{
    return avl.raiz() != nullptr;
}


void MainWindow::on_B_EliminarAvl_clicked()
{
    if (estructuraSeleccionada != "AVL") {
        QMessageBox::information(this, "AVL", "Seleccione 'AVL' en el combo primero.");
        return;
    }

    const int valor = ui->Sb_EliminarAvl->value();

    if (!avl.raiz()) {
        QMessageBox::information(this, "AVL", "El árbol está vacío.");
        return;
    }

    animarEliminacionNodoAVL(valor);  // ← Llamamos la animación
}
void MainWindow::animarEliminacionNodoAVL(int valor)
{
    if (!avl.raiz()) {
        QMessageBox::information(this, "AVL", "El árbol está vacío.");
        return;
    }

    //  Bloquear botones
    ui->B_EliminarAvl->setEnabled(false);
    ui->B_ADDAVL->setEnabled(false);
     ui->B_BuscarAvl->setEnabled(false);
       ui->B_ConvertirBST->setEnabled(false);


    ArbolAVL::Nodo* raiz = avl.raiz();

    QHash<ArbolAVL::Nodo*, QPointF> posiciones;
    QHash<ArbolAVL::Nodo*, int> mapaProfundidad, mapaAltura, mapaBalance;
    int xContador = 0;
    organizarAVL(raiz, 0, xContador, posiciones, mapaProfundidad, mapaAltura, mapaBalance);

    QVector<ArbolAVL::Nodo*> camino;
    ArbolAVL::Nodo* actual = raiz;
    while (actual) {
        camino.append(actual);
        if (valor == actual->clave) break;
        else if (valor < actual->clave) actual = actual->izquierdo;
        else actual = actual->derecho;
    }

    if (camino.isEmpty() || camino.last()->clave != valor) {
        QMessageBox::information(this, "AVL", "El valor no existe en el árbol.");
        ui->B_EliminarAvl->setEnabled(true);
        ui->B_ADDAVL->setEnabled(true);
         ui->B_BuscarAvl->setEnabled(true);
           ui->B_ConvertirBST->setEnabled(true);

        return;
    }

    scene->clear();
    dibujarAVL();

    const int anchoNodo = 72;
    const int altoNodo  = 50;

    QTimer* timer = new QTimer(this);
    int i = 0;
    QGraphicsRectItem* cursor = nullptr;

    connect(timer, &QTimer::timeout, this, [=]() mutable {
        if (cursor) { scene->removeItem(cursor); delete cursor; cursor = nullptr; }

        if (i < camino.size()) {
            ArbolAVL::Nodo* n = camino[i];
            QPointF pos = posiciones[n];
            QPen pen(Qt::yellow, 3);
            QBrush brush(QColor(255, 255, 0, 60));
            cursor = scene->addRect(pos.x(), pos.y(), anchoNodo, altoNodo, pen, brush);
            cursor->setZValue(20);
            ++i;
        } else {
            timer->stop();
            if (cursor) { scene->removeItem(cursor); delete cursor; cursor = nullptr; }

            ArbolAVL::Nodo* nodoAEliminar = camino.last();
            QPointF posNodo = posiciones[nodoAEliminar];

            auto* rojoFade = scene->addRect(posNodo.x(), posNodo.y(), anchoNodo, altoNodo,
                                            QPen(Qt::red, 3), QBrush(QColor(255, 0, 0, 200)));
            rojoFade->setZValue(21);

            // --- Caso 1: sucesor (dos hijos) ---
            ArbolAVL::Nodo* sucesor = nullptr;
            if (nodoAEliminar->izquierdo && nodoAEliminar->derecho) {
                ArbolAVL::Nodo* m = nodoAEliminar->derecho;
                while (m && m->izquierdo) m = m->izquierdo;
                sucesor = m;
            }

            if (sucesor && posiciones.contains(sucesor)) {
                QPointF posSuc = posiciones[sucesor];
                QPointF posDestino = posNodo;

                QPen trayPen(Qt::darkBlue, 2, Qt::DashLine);
                auto* trayecto = scene->addLine(QLineF(
                                                    posSuc.x() + anchoNodo / 2.0, posSuc.y() + altoNodo / 2.0,
                                                    posDestino.x() + anchoNodo / 2.0, posDestino.y() + altoNodo / 2.0
                                                    ), trayPen);
                trayecto->setZValue(10);

                QGraphicsRectItem* nodoMovil = scene->addRect(
                    QRectF(posSuc.x(), posSuc.y(), anchoNodo, altoNodo),
                    QPen(Qt::blue, 3), QBrush(QColor(100, 100, 255, 80))
                    );
                nodoMovil->setZValue(22);

                QGraphicsTextItem* textoMovil = scene->addText(QString::number(sucesor->clave), QFont("Arial", 12, QFont::Bold));
                QRectF br = textoMovil->boundingRect();
                textoMovil->setPos(posSuc.x() + (anchoNodo - br.width()) / 2.0,
                                   posSuc.y() + (altoNodo - br.height()) / 2.0);
                textoMovil->setDefaultTextColor(Qt::blue);
                textoMovil->setZValue(23);

                const int pasos = 30;
                const int intervalo = 30;
                int pasoActual = 0;
                QPointF delta = (posDestino - posSuc) / pasos;

                QTimer* animTimer = new QTimer(this);
                connect(animTimer, &QTimer::timeout, this, [=]() mutable {
                    if (pasoActual >= pasos) {
                        animTimer->stop(); animTimer->deleteLater();
                        scene->removeItem(nodoMovil); delete nodoMovil;
                        scene->removeItem(textoMovil); delete textoMovil;
                        scene->removeItem(rojoFade); delete rojoFade;
                        scene->removeItem(trayecto); delete trayecto;
                        avl.eliminar(valor);
                        dibujarAVL();
                        ui->B_EliminarAvl->setEnabled(true);
                        ui->B_ADDAVL->setEnabled(true);
                         ui->B_BuscarAvl->setEnabled(true);
                           ui->B_ConvertirBST->setEnabled(true);

                        return;
                    }
                    nodoMovil->moveBy(delta.x(), delta.y());
                    textoMovil->moveBy(delta.x(), delta.y());
                    int opacidad = 200 - pasoActual * (200 / pasos);
                    rojoFade->setBrush(QBrush(QColor(255, 0, 0, std::max(opacidad, 0))));
                    ++pasoActual;
                });
                animTimer->start(intervalo);

            } else {
                // --- Caso 2: un hijo (predecesor directo) ---
                ArbolAVL::Nodo* hijo = nullptr;
                if (nodoAEliminar->izquierdo && !nodoAEliminar->derecho)
                    hijo = nodoAEliminar->izquierdo;
                else if (!nodoAEliminar->izquierdo && nodoAEliminar->derecho)
                    hijo = nodoAEliminar->derecho;

                if (hijo && posiciones.contains(hijo)) {
                    QPointF posHijo = posiciones[hijo];
                    QPointF posDestino = posNodo;

                    QPen trayPen(Qt::darkGreen, 2, Qt::DashLine);
                    auto* trayecto = scene->addLine(QLineF(
                                                        posHijo.x() + anchoNodo / 2.0, posHijo.y() + altoNodo / 2.0,
                                                        posDestino.x() + anchoNodo / 2.0, posDestino.y() + altoNodo / 2.0
                                                        ), trayPen);
                    trayecto->setZValue(10);

                    QGraphicsRectItem* nodoMovil = scene->addRect(
                        QRectF(posHijo.x(), posHijo.y(), anchoNodo, altoNodo),
                        QPen(Qt::darkGreen, 3), QBrush(QColor(0, 200, 0, 80))
                        );
                    nodoMovil->setZValue(22);

                    QGraphicsTextItem* textoMovil = scene->addText(QString::number(hijo->clave), QFont("Arial", 12, QFont::Bold));
                    QRectF br = textoMovil->boundingRect();
                    textoMovil->setPos(posHijo.x() + (anchoNodo - br.width()) / 2.0,
                                       posHijo.y() + (altoNodo - br.height()) / 2.0);
                    textoMovil->setDefaultTextColor(Qt::darkGreen);
                    textoMovil->setZValue(23);

                    const int pasos = 30;
                    const int intervalo = 30;
                    int pasoActual = 0;
                    QPointF delta = (posDestino - posHijo) / pasos;

                    QTimer* animTimer = new QTimer(this);
                    connect(animTimer, &QTimer::timeout, this, [=]() mutable {
                        if (pasoActual >= pasos) {
                            animTimer->stop(); animTimer->deleteLater();
                            scene->removeItem(nodoMovil); delete nodoMovil;
                            scene->removeItem(textoMovil); delete textoMovil;
                            scene->removeItem(rojoFade); delete rojoFade;
                            scene->removeItem(trayecto); delete trayecto;
                            avl.eliminar(valor);
                            dibujarAVL();
                            ui->B_EliminarAvl->setEnabled(true);
                            ui->B_ADDAVL->setEnabled(true);
                            ui->B_BuscarAvl->setEnabled(true);
                              ui->B_ConvertirBST->setEnabled(true);
                            return;
                        }
                        nodoMovil->moveBy(delta.x(), delta.y());
                        textoMovil->moveBy(delta.x(), delta.y());
                        int opacidad = 200 - pasoActual * (200 / pasos);
                        rojoFade->setBrush(QBrush(QColor(255, 0, 0, std::max(opacidad, 0))));
                        ++pasoActual;
                    });
                    animTimer->start(intervalo);

                } else {
                    // --- Caso 3: sin hijos (fade-out simple) ---
                    const int pasos = 30;
                    const int intervalo = 30;
                    int pasoActual = 0;
                    QTimer* fadeTimer = new QTimer(this);
                    connect(fadeTimer, &QTimer::timeout, this, [=]() mutable {
                        if (pasoActual >= pasos) {
                            fadeTimer->stop(); fadeTimer->deleteLater();
                            scene->removeItem(rojoFade); delete rojoFade;
                            avl.eliminar(valor);
                            dibujarAVL();
                            ui->B_EliminarAvl->setEnabled(true);
                            ui->B_ADDAVL->setEnabled(true);
                            ui->B_BuscarAvl->setEnabled(true);
                              ui->B_ConvertirBST->setEnabled(true);
                            return;
                        }
                        int opacidad = 200 - pasoActual * (200 / pasos);
                        rojoFade->setBrush(QBrush(QColor(255, 0, 0, std::max(opacidad, 0))));
                        ++pasoActual;
                    });
                    fadeTimer->start(intervalo);
                }
            }
        }
    });

    timer->start(500);
}

void MainWindow::on_B_BuscarAvl_clicked()
{
    if (estructuraSeleccionada != "AVL") {
        QMessageBox::information(this, "AVL", "Seleccione 'AVL' en el combo primero.");
        return;
    }

    const int valor = ui->Sb_BuscarAvl->value();

    if (!avl.raiz()) {
        QMessageBox::information(this, "AVL", "El árbol está vacío.");
        return;
    }

    //  Bloquear botones durante animación
    ui->B_BuscarAvl->setEnabled(false);
    ui->B_EliminarAvl->setEnabled(false);
    ui->B_ADDAVL->setEnabled(false);
     ui->B_ConvertirBST->setEnabled(false);

    // Redibujar árbol y obtener posiciones
    scene->clear();
    dibujarAVL();

    QHash<ArbolAVL::Nodo*, QPointF> posiciones;
    QHash<ArbolAVL::Nodo*, int> mapaProfundidad, mapaAltura, mapaBalance;
    int xContador = 0;
    organizarAVL(avl.raiz(), 0, xContador, posiciones, mapaProfundidad, mapaAltura, mapaBalance);

    const int anchoNodo = 72;
    const int altoNodo = 50;

    // Preparar animación
    QGraphicsRectItem* cursor = nullptr;
    ArbolAVL::Nodo* actual = avl.raiz();

    QTimer* timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [=]() mutable {
        if (cursor) {
            scene->removeItem(cursor);
            delete cursor;
            cursor = nullptr;
        }

        if (!actual) {
            //  No encontrado
            QMessageBox::information(this, "Buscar", "Valor no encontrado.");
            ui->B_BuscarAvl->setEnabled(true);
            ui->B_EliminarAvl->setEnabled(true);
            ui->B_ADDAVL->setEnabled(true);
             ui->B_ConvertirBST->setEnabled(true);
            timer->stop();
            timer->deleteLater();
            return;
        }

        QPointF pos = posiciones[actual];
        cursor = scene->addRect(pos.x(), pos.y(), anchoNodo, altoNodo,
                                    QPen(Qt::yellow, 3), QBrush(QColor(255, 255, 0, 60)));
        cursor->setZValue(20);

        if (valor == actual->clave) {
            //  Encontrado
            cursor->setPen(QPen(Qt::green, 3));
            cursor->setBrush(QBrush(QColor(0, 255, 0, 80)));

            QTimer::singleShot(300, this, [=]() {
                QMessageBox::information(this, "Buscar",
                                         QString("Valor %1 encontrado en el árbol.").arg(valor));
                if (cursor) {
                    scene->removeItem(cursor);
                    delete cursor;
                }
                ui->B_BuscarAvl->setEnabled(true);
                ui->B_EliminarAvl->setEnabled(true);
                ui->B_ADDAVL->setEnabled(true);
                ui->B_ConvertirBST->setEnabled(true);
            });

            timer->stop();
            timer->deleteLater();
            return;
        }

        // Avanzar al siguiente nodo
        actual = (valor < actual->clave) ? actual->izquierdo : actual->derecho;

    });

    timer->start(500); // tiempo entre pasos
}

void MainWindow::on_B_ConvertirAVL_clicked()
{
    if (!bst.raiz()) {
        QMessageBox::information(this, "BST vacío", "No hay datos en el BST para convertir.");
        return;
    }

    // Deshabilitar botones durante la animación
    ui->B_ADDAVL->setEnabled(false);
    ui->B_EliminarAvl->setEnabled(false);
    ui->B_BuscarAvl->setEnabled(false);
    ui->B_ConvertirAVL->setEnabled(false);
    ui->B_ConvertirBST->setEnabled(false);
    ui->B_SeleccionarEstrutura->setEnabled(false);


    // 1. Obtener claves del BST en inorden
    QVector<int> claves;
    recorrerInordenBSTAnimacion(bst.raiz(), claves);

    // 2. Limpiar AVL actual
    reiniciarEstadoAVL();

    // 3. Cambiar a vista AVL
    estructuraSeleccionada = "AVL";
    ui->Lb_Estructura->setText("AVL");
    ui->stackedWidget->setCurrentIndex(3);

    // 4. Insertar con animación paso a paso
    int i = 0;
    QTimer* timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [=]() mutable {
        if (i >= claves.size()) {
            timer->stop();
            timer->deleteLater();

            // Volver a habilitar botones
            ui->B_ADDAVL->setEnabled(true);
            ui->B_EliminarAvl->setEnabled(true);
            ui->B_BuscarAvl->setEnabled(true);
            ui->B_ConvertirAVL->setEnabled(true);
            ui->B_ConvertirBST->setEnabled(true);
            ui->B_SeleccionarEstrutura->setEnabled(true);


            QMessageBox::information(this, "Conversión completada", "Se ha convertido el BST a AVL con éxito.");
            return;
        }

        avl.insertar(claves[i]);
        dibujarAVL();

        ++i;
    });

    timer->start(500); // 500ms entre inserciones
}



void MainWindow::recorrerEInsertarDesdeBST(ArbolBST::Nodo* nodo)
{
    if (!nodo) return;

    recorrerEInsertarDesdeBST(nodo->izquierdo);
    avl.insertar(nodo->clave); // Asumiendo que `avl` es tu objeto de tipo AVL
    recorrerEInsertarDesdeBST(nodo->derecho);
}
void MainWindow::recorrerInordenBSTAnimacion(ArbolBST::Nodo* nodo, QVector<int>& claves)
{
    if (!nodo) return;
    recorrerInordenBSTAnimacion(nodo->izquierdo, claves);
    claves.append(nodo->clave);
    recorrerInordenBSTAnimacion(nodo->derecho, claves);
}


void MainWindow::on_B_ConvertirBST_clicked()
{
    if (estructuraSeleccionada != "AVL") {
        QMessageBox::information(this, "Convertir a BST", "Primero seleccione AVL para convertir.");
        return;
    }

    if (!avl.raiz()) {
        QMessageBox::information(this, "Convertir a BST", "El árbol AVL está vacío.");
        return;
    }

    // 1. Limpiar BST actual
    reiniciarEstadoBST();

    // 2. Obtener las claves en orden
    QVector<int> claves;
    recorrerInordenAVLAnimacion(avl.raiz(), claves);

    // 3. Cambiar estructura y vista
    estructuraSeleccionada = "BST";
    ui->Lb_Estructura->setText("BST");
    ui->stackedWidget->setCurrentIndex(2);

    // 4. Bloquear botones durante la animación
    ui->B_AddArbol->setEnabled(false);
    ui->B_EliminarArbol->setEnabled(false);
    ui->B_BuscarArbol->setEnabled(false);
    ui->B_ConvertirBST->setEnabled(false);
    ui->B_ConvertirAVL->setEnabled(false);
    ui->B_SeleccionarEstrutura->setEnabled(false);  // Desactiva selección



    // 5. Insertar paso a paso con animación
    int index = 0;
    QTimer* timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [=]() mutable {
        if (index >= claves.size()) {
            timer->stop();
            timer->deleteLater();

            // Activar botones nuevamente
            ui->B_AddArbol->setEnabled(true);
            ui->B_EliminarArbol->setEnabled(true);
            ui->B_BuscarArbol->setEnabled(true);
            ui->B_ConvertirBST->setEnabled(true);
            ui->B_ConvertirAVL->setEnabled(true);
            ui->B_SeleccionarEstrutura->setEnabled(true);



            QMessageBox::information(nullptr, "Conversión completada", "Se ha convertido el árbol AVL a BST.");

            return;
        }

        int valor = claves[index++];
        bst.insertar(valor);
        scene->clear();
        dibujarBST();

        // Dibujar marco verde para el nodo recién insertado
        QHash<ArbolBST::Nodo*, QPointF> posiciones;
        QHash<ArbolBST::Nodo*, int> prof, alt, bal;
        int x = 0;
        organizarBST(bst.raiz(), 0, x, posiciones, prof, alt, bal);

        for (auto it = posiciones.begin(); it != posiciones.end(); ++it) {
            if (it.key()->clave == valor) {
                QRectF r(it.value().x(), it.value().y(), 72, 50);
                scene->addRect(r, QPen(Qt::black, 3) );
                break;
            }
        }
    });

    timer->start(500);  // cada 500 ms inserta un nodo
}

void MainWindow::recorrerInordenAVLAnimacion(ArbolAVL::Nodo* nodo, QVector<int>& claves)
{
    if (!nodo) return;
    recorrerInordenAVLAnimacion(nodo->izquierdo, claves);

    recorrerInordenAVLAnimacion(nodo->derecho, claves);
     claves.append(nodo->clave);
}

