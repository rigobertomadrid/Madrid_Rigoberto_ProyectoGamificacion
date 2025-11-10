#include "VentanaLogros.h"
#include <QVBoxLayout>
#include <QHeaderView>
#include <QFontDatabase>
#include <QPalette>
#include <QBrush>

VentanaLogros::VentanaLogros(GestorLogros *gestor, QWidget *parent)
    : QDialog(parent), gestorLogros(gestor) {
    setWindowFlags(Qt::FramelessWindowHint | Qt::Dialog);
    setModal(true);
    setFixedSize(620, 500);

    QPalette pal;
    pal.setColor(QPalette::Window, QColor("#f6c350"));
    setPalette(pal);
    setAutoFillBackground(true);

    configurarInterfaz();
    llenarTabla();
}

void VentanaLogros::configurarInterfaz() {
    QVBoxLayout *lay = new QVBoxLayout(this);

    int id = QFontDatabase::addApplicationFont(":/Fonts/PressStart2P-Regular.ttf");
    QString family = QFontDatabase::applicationFontFamilies(id).value(0);
    QFont fuente(family, 8);

    lblTitulo = new QLabel("LOGROS", this);
    lblTitulo->setFont(QFont(family, 10, QFont::Bold));
    lblTitulo->setAlignment(Qt::AlignCenter);
    lblTitulo->setStyleSheet(
        "QLabel {"
        " background-color: qlineargradient(spread:pad, x1:0, y1:0, x2:0, y2:1, stop:0 #f6c350, stop:1 #a25b1f);"
        " color: white;"
        " border: 4px solid #3b1a00;"
        " padding: 8px;"
        " border-radius: 8px;"
        "}"
        );

    QWidget *cabecera = new QWidget(this);
    QHBoxLayout *hLay = new QHBoxLayout(cabecera);
    lblUsuario = new QLabel(this);
    lblPuntos = new QLabel(this);
    lblUsuario->setFont(fuente);
    lblPuntos->setFont(fuente);
    lblUsuario->setStyleSheet("color: #3b1a00;");
    lblPuntos->setStyleSheet("color: #3b1a00;");
    hLay->addWidget(lblUsuario);
    hLay->addStretch();
    hLay->addWidget(lblPuntos);

    tabla = new QTableWidget(this);
    tabla->setColumnCount(3);
    QStringList headers = {"Logro", "Pts", "Estado"};
    tabla->setHorizontalHeaderLabels(headers);
    tabla->horizontalHeader()->setStretchLastSection(true);
    tabla->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabla->setSelectionMode(QAbstractItemView::NoSelection);
    tabla->setFont(fuente);
    tabla->horizontalHeader()->setStyleSheet("QHeaderView::section { background-color: #3b1a00; color: white; }");
    tabla->setStyleSheet(
        "QTableWidget {"
        " background-color: #fff8dc;"
        " color: black;"
        " gridline-color: #3b1a00;"
        "}"
        "QTableWidget::item {"
        " padding: 4px;"
        "}"
        );

    btnCerrar = new QPushButton("CERRAR", this);
    btnCerrar->setFont(fuente);
    btnCerrar->setStyleSheet(
        "QPushButton {"
        " background-color: qlineargradient(spread:pad, x1:0, y1:0, x2:0, y2:1, stop:0 #f6c350, stop:1 #a25b1f);"
        " color: #fff8dc;"
        " border: 3px solid #3b1a00;"
        " border-radius: 6px;"
        " padding: 6px;"
        " font-weight: bold;"
        "}"
        "QPushButton:hover {"
        " background-color: qlineargradient(spread:pad, x1:0, y1:0, x2:0, y2:1, stop:0 #ffd36f, stop:1 #c26d26);"
        "}"
        );
    connect(btnCerrar, &QPushButton::clicked, this, &VentanaLogros::close);

    lay->addWidget(lblTitulo);
    lay->addWidget(cabecera);
    lay->addWidget(tabla);
    lay->addWidget(btnCerrar);
}

void VentanaLogros::llenarTabla() {
    QVector<Logro> lista = gestorLogros->obtenerLista();
    tabla->setRowCount(lista.size());

    lblUsuario->setText("Usuario: " + gestorLogros->getUsuario());
    lblPuntos->setText("Puntos: " + QString::number(gestorLogros->obtenerPuntajeTotal()));

    for (int i = 0; i < lista.size(); ++i) {
        auto *nombreItem = new QTableWidgetItem(lista[i].nombre);
        auto *puntosItem = new QTableWidgetItem(QString::number(lista[i].puntos));
        auto *estadoItem = new QTableWidgetItem(lista[i].completado ? "✔" : "—");

        nombreItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        puntosItem->setTextAlignment(Qt::AlignCenter);
        estadoItem->setTextAlignment(Qt::AlignCenter);

        tabla->setItem(i, 0, nombreItem);
        tabla->setItem(i, 1, puntosItem);
        tabla->setItem(i, 2, estadoItem);
    }
    tabla->resizeColumnsToContents();
    tabla->setColumnWidth(0, 350);
    tabla->setColumnWidth(1, 60);
    tabla->setColumnWidth(2, 100);
    tabla->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    tabla->verticalHeader()->setDefaultSectionSize(36);
}
