#include "VentanaTablero.h"
#include <QFontDatabase>
#include <QPalette>
#include <QHeaderView>
#include "GestorUsuarios.h"
#include "GestorLogros.h"

VentanaTablero::VentanaTablero(GestorUsuarios *gestor, QWidget *parent)
    : QDialog(parent), gestorUsuarios(gestor) {
    setModal(true);
    setWindowTitle("Tablero del Conocimiento");

    configurarInterfaz();
    cargarDatos();

    if (!jugadores.isEmpty())
        quicksort(jugadores, 0, jugadores.size() - 1);

    llenarTabla();
}

void VentanaTablero::configurarInterfaz() {
    QPalette pal;
    pal.setColor(QPalette::Window, QColor("#f1c48b"));
    setPalette(pal);
    setAutoFillBackground(true);

    setFixedSize(900, 600);

    int id = QFontDatabase::addApplicationFont(":/Fonts/PressStart2P-Regular.ttf");
    QString family = QFontDatabase::applicationFontFamilies(id).value(0);
    if (family.isEmpty())
        family = "Courier New";

    lblTitulo = new QLabel("TABLERO DEL CONOCIMIENTO\n(Ordenado por puntos)", this);
    lblTitulo->setAlignment(Qt::AlignCenter);
    lblTitulo->setGeometry(80, 30, width() - 160, 70);
    lblTitulo->setStyleSheet(
        "QLabel {"
        " background-color: qlineargradient(spread:pad, x1:0, y1:0, x2:0, y2:1,"
        "  stop:0 #f6c350, stop:1 #a25b1f);"
        " color: white;"
        " border: 4px solid #3b1a00;"
        " padding: 6px;"
        " font-family: 'Press Start 2P';"
        " font-size: 11px;"
        "}"
        );

    tabla = new QTableWidget(this);
    tabla->setColumnCount(2);
    tabla->setHorizontalHeaderLabels(QStringList() << "Usuario" << "Puntos");
    tabla->setGeometry(50, 120, width() - 100, height() - 210);

    tabla->setStyleSheet(
        "QHeaderView::section {"
        " background-color: #5b2c00;"
        " color: white;"
        " font-family: 'Press Start 2P';"
        " font-size: 11px;"
        " padding: 6px;"
        " border: none;"
        "}"
        "QTableWidget {"
        " background-color: #fff8dc;"
        " gridline-color: #3b1a00;"
        " border: 3px solid #3b1a00;"
        "}"
        "QTableWidget::item {"
        " color: black;"                          // texto negro
        " font-family: 'Press Start 2P';"         // fuente del proyecto
        " font-size: 11px;"                       // más grande
        " padding: 8px;"
        "}"
        "QTableWidget::item:selected {"
        " background-color: transparent;"         // sin selección roja
        " color: black;"
        "}"
    );

    tabla->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tabla->verticalHeader()->setVisible(false);
    tabla->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabla->setSelectionMode(QAbstractItemView::NoSelection);
    tabla->setAlternatingRowColors(false);
     tabla->verticalHeader()->setDefaultSectionSize(42);

    btnVolver = new QPushButton("VOLVER", this);
    btnVolver->setGeometry((width() - 230) / 2, height() - 70, 230, 48);
    btnVolver->setStyleSheet(
        "QPushButton {"
        " background-color: qlineargradient(spread:pad, x1:0, y1:0, x2:0, y2:1,"
        "  stop:0 #f6c350, stop:1 #a25b1f);"
        " color: #fff8dc;"
        " border: 4px solid #3b1a00;"
        " font-family: 'Press Start 2P';"
        " font-size: 10px;"
        " padding: 8px;"
        "}"
        "QPushButton:hover {"
        " background-color: qlineargradient(spread:pad, x1:0, y1:0, x2:0, y2:1,"
        "  stop:0 #ffd36f, stop:1 #c26d26);"
        "}"
        "QPushButton:pressed {"
        " background-color: #8f551c;"
        "}"
        );
    connect(btnVolver, &QPushButton::clicked, this, &QDialog::reject);
}

void VentanaTablero::cargarDatos() {
    jugadores.clear();
    if (!gestorUsuarios)
        return;

    QList<Usuario> lista = gestorUsuarios->obtenerUsuarios();

    for (const Usuario &u : lista) {
        JugadorPuntaje jp;
        jp.nombre = u.nombre;

        jp.puntos = cargarPuntosUsuario(u.nombre);

        jugadores.append(jp);
    }
}

int VentanaTablero::cargarPuntosUsuario(const QString &nombreUsuario) {

    GestorLogros gestor(nombreUsuario);
    return gestor.obtenerPuntajeTotal();
}

void VentanaTablero::llenarTabla() {
    tabla->setRowCount(jugadores.size());

    for (int i = 0; i < jugadores.size(); ++i) {
        auto *itemNombre = new QTableWidgetItem(jugadores[i].nombre);
        auto *itemPuntos = new QTableWidgetItem(QString::number(jugadores[i].puntos));

        itemNombre->setTextAlignment(Qt::AlignLeft  | Qt::AlignVCenter);
        itemPuntos->setTextAlignment(Qt::AlignCenter);

        tabla->setItem(i, 0, itemNombre);
        tabla->setItem(i, 1, itemPuntos);
    }
}
