/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.7.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QStackedWidget *Sw_Menu;
    QWidget *page;
    QLabel *label;
    QPushButton *B_IngresarVisualizador;
    QPushButton *B_SalirDelSistema;
    QWidget *page_2;
    QLabel *label_2;
    QComboBox *comboBox;
    QLabel *label_3;
    QPushButton *B_SeleccionarEstrutura;
    QStackedWidget *stackedWidget;
    QWidget *page_3;
    QLabel *label_6;
    QLabel *label_7;
    QLabel *label_8;
    QSpinBox *spinBox;
    QSpinBox *spinBox_2;
    QSpinBox *spinBox_3;
    QPushButton *pushButton_3;
    QPushButton *pushButton_4;
    QPushButton *pushButton_5;
    QWidget *page_4;
    QPushButton *B_SalirMenu;
    QCheckBox *Cb_ModoOscuro;
    QPushButton *pushButton;
    QPushButton *pushButton_2;
    QGraphicsView *graphicsView;
    QLabel *label_4;
    QLabel *label_5;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1141, 719);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        Sw_Menu = new QStackedWidget(centralwidget);
        Sw_Menu->setObjectName("Sw_Menu");
        Sw_Menu->setGeometry(QRect(10, 10, 1111, 651));
        QFont font;
        font.setFamilies({QString::fromUtf8("Arial Black")});
        font.setPointSize(13);
        Sw_Menu->setFont(font);
        Sw_Menu->setStyleSheet(QString::fromUtf8("background-color: rgb(170, 255, 255);"));
        page = new QWidget();
        page->setObjectName("page");
        label = new QLabel(page);
        label->setObjectName("label");
        label->setGeometry(QRect(350, 50, 511, 81));
        QFont font1;
        font1.setFamilies({QString::fromUtf8("Arial Black")});
        font1.setPointSize(25);
        label->setFont(font1);
        B_IngresarVisualizador = new QPushButton(page);
        B_IngresarVisualizador->setObjectName("B_IngresarVisualizador");
        B_IngresarVisualizador->setGeometry(QRect(410, 210, 281, 81));
        B_IngresarVisualizador->setFont(font);
        B_IngresarVisualizador->setCursor(QCursor(Qt::OpenHandCursor));
        B_IngresarVisualizador->setMouseTracking(false);
        B_IngresarVisualizador->setFlat(true);
        B_SalirDelSistema = new QPushButton(page);
        B_SalirDelSistema->setObjectName("B_SalirDelSistema");
        B_SalirDelSistema->setGeometry(QRect(410, 350, 281, 81));
        B_SalirDelSistema->setFont(font);
        B_SalirDelSistema->setCursor(QCursor(Qt::OpenHandCursor));
        B_SalirDelSistema->setFlat(true);
        Sw_Menu->addWidget(page);
        page_2 = new QWidget();
        page_2->setObjectName("page_2");
        label_2 = new QLabel(page_2);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(460, 0, 211, 41));
        QFont font2;
        font2.setFamilies({QString::fromUtf8("Arial Black")});
        font2.setPointSize(10);
        label_2->setFont(font2);
        comboBox = new QComboBox(page_2);
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->setObjectName("comboBox");
        comboBox->setGeometry(QRect(40, 190, 211, 26));
        QFont font3;
        font3.setFamilies({QString::fromUtf8("Arial")});
        font3.setPointSize(9);
        comboBox->setFont(font3);
        label_3 = new QLabel(page_2);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(40, 150, 221, 21));
        QFont font4;
        font4.setFamilies({QString::fromUtf8("Arial")});
        font4.setPointSize(13);
        label_3->setFont(font4);
        B_SeleccionarEstrutura = new QPushButton(page_2);
        B_SeleccionarEstrutura->setObjectName("B_SeleccionarEstrutura");
        B_SeleccionarEstrutura->setGeometry(QRect(40, 260, 211, 61));
        QFont font5;
        font5.setFamilies({QString::fromUtf8("Arial")});
        font5.setPointSize(11);
        B_SeleccionarEstrutura->setFont(font5);
        stackedWidget = new QStackedWidget(page_2);
        stackedWidget->setObjectName("stackedWidget");
        stackedWidget->setGeometry(QRect(300, 110, 791, 111));
        page_3 = new QWidget();
        page_3->setObjectName("page_3");
        label_6 = new QLabel(page_3);
        label_6->setObjectName("label_6");
        label_6->setGeometry(QRect(20, 20, 131, 31));
        label_7 = new QLabel(page_3);
        label_7->setObjectName("label_7");
        label_7->setGeometry(QRect(240, 20, 121, 31));
        label_8 = new QLabel(page_3);
        label_8->setObjectName("label_8");
        label_8->setGeometry(QRect(470, 20, 101, 31));
        spinBox = new QSpinBox(page_3);
        spinBox->setObjectName("spinBox");
        spinBox->setGeometry(QRect(160, 20, 61, 31));
        spinBox_2 = new QSpinBox(page_3);
        spinBox_2->setObjectName("spinBox_2");
        spinBox_2->setGeometry(QRect(370, 20, 61, 31));
        spinBox_3 = new QSpinBox(page_3);
        spinBox_3->setObjectName("spinBox_3");
        spinBox_3->setGeometry(QRect(590, 20, 61, 31));
        pushButton_3 = new QPushButton(page_3);
        pushButton_3->setObjectName("pushButton_3");
        pushButton_3->setGeometry(QRect(70, 70, 93, 29));
        pushButton_3->setFont(font3);
        pushButton_4 = new QPushButton(page_3);
        pushButton_4->setObjectName("pushButton_4");
        pushButton_4->setGeometry(QRect(290, 70, 93, 29));
        pushButton_4->setFont(font3);
        pushButton_5 = new QPushButton(page_3);
        pushButton_5->setObjectName("pushButton_5");
        pushButton_5->setGeometry(QRect(520, 70, 93, 29));
        pushButton_5->setFont(font3);
        stackedWidget->addWidget(page_3);
        page_4 = new QWidget();
        page_4->setObjectName("page_4");
        stackedWidget->addWidget(page_4);
        B_SalirMenu = new QPushButton(page_2);
        B_SalirMenu->setObjectName("B_SalirMenu");
        B_SalirMenu->setGeometry(QRect(40, 350, 211, 61));
        B_SalirMenu->setFont(font5);
        Cb_ModoOscuro = new QCheckBox(page_2);
        Cb_ModoOscuro->setObjectName("Cb_ModoOscuro");
        Cb_ModoOscuro->setGeometry(QRect(20, 610, 171, 24));
        Cb_ModoOscuro->setFont(font5);
        pushButton = new QPushButton(page_2);
        pushButton->setObjectName("pushButton");
        pushButton->setGeometry(QRect(10, 10, 93, 29));
        pushButton->setFont(font3);
        pushButton_2 = new QPushButton(page_2);
        pushButton_2->setObjectName("pushButton_2");
        pushButton_2->setGeometry(QRect(120, 10, 93, 29));
        pushButton_2->setFont(font3);
        graphicsView = new QGraphicsView(page_2);
        graphicsView->setObjectName("graphicsView");
        graphicsView->setGeometry(QRect(290, 240, 801, 391));
        graphicsView->setStyleSheet(QString::fromUtf8("\n"
"background-color: rgb(170, 255, 255);"));
        label_4 = new QLabel(page_2);
        label_4->setObjectName("label_4");
        label_4->setGeometry(QRect(430, 60, 161, 20));
        label_5 = new QLabel(page_2);
        label_5->setObjectName("label_5");
        label_5->setGeometry(QRect(610, 60, 231, 20));
        Sw_Menu->addWidget(page_2);
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1141, 26));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        Sw_Menu->setCurrentIndex(0);
        stackedWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", " Estructuras de Datos", nullptr));
        B_IngresarVisualizador->setText(QCoreApplication::translate("MainWindow", "INGRESAR", nullptr));
        B_SalirDelSistema->setText(QCoreApplication::translate("MainWindow", "SALIR", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "Visualizador Grafico", nullptr));
        comboBox->setItemText(0, QCoreApplication::translate("MainWindow", "Ninguno", nullptr));
        comboBox->setItemText(1, QCoreApplication::translate("MainWindow", "Stack", nullptr));
        comboBox->setItemText(2, QCoreApplication::translate("MainWindow", "Queue", nullptr));
        comboBox->setItemText(3, QCoreApplication::translate("MainWindow", "Linked List", nullptr));
        comboBox->setItemText(4, QCoreApplication::translate("MainWindow", "Double Linked List", nullptr));
        comboBox->setItemText(5, QCoreApplication::translate("MainWindow", "BST", nullptr));
        comboBox->setItemText(6, QCoreApplication::translate("MainWindow", "AVL", nullptr));

        label_3->setText(QCoreApplication::translate("MainWindow", "Seleccione Estructura:", nullptr));
        B_SeleccionarEstrutura->setText(QCoreApplication::translate("MainWindow", "Seleccionar", nullptr));
        label_6->setText(QCoreApplication::translate("MainWindow", "Ingresar :", nullptr));
        label_7->setText(QCoreApplication::translate("MainWindow", "Eliminar:", nullptr));
        label_8->setText(QCoreApplication::translate("MainWindow", "Buscar:", nullptr));
        pushButton_3->setText(QCoreApplication::translate("MainWindow", "Ingresar", nullptr));
        pushButton_4->setText(QCoreApplication::translate("MainWindow", "Eliminar", nullptr));
        pushButton_5->setText(QCoreApplication::translate("MainWindow", "Buscar", nullptr));
        B_SalirMenu->setText(QCoreApplication::translate("MainWindow", "Salir", nullptr));
        Cb_ModoOscuro->setText(QCoreApplication::translate("MainWindow", "Modo Oscuro", nullptr));
        pushButton->setText(QCoreApplication::translate("MainWindow", "Abrir", nullptr));
        pushButton_2->setText(QCoreApplication::translate("MainWindow", "Guardar", nullptr));
        label_4->setText(QCoreApplication::translate("MainWindow", "Estructura:", nullptr));
        label_5->setText(QCoreApplication::translate("MainWindow", "TextLabel", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
