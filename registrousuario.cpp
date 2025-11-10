#include "RegistroUsuario.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QDir>
#include <QMessageBox>
#include <QFontDatabase>

RegistroUsuario::RegistroUsuario(GestorUsuarios *gestorUsuarios, QWidget *parent)
    : QDialog(parent), gestor(gestorUsuarios)
{
    setWindowTitle("Registro de usuario");
    setFixedSize(360, 200);
    aplicarEstiloVentana();

    int id = QFontDatabase::addApplicationFont(":/Fonts/PressStart2P-Regular.ttf");
    QString family = QFontDatabase::applicationFontFamilies(id).value(0);
    QFont f(family, 8);

    QVBoxLayout *lay = new QVBoxLayout(this);
    QLabel *lbl = new QLabel("Ingrese su nombre:");
    lbl->setFont(f);
    lbl->setStyleSheet("color: #fff8dc;");

    entradaNombre = new QLineEdit();
    entradaNombre->setFont(f);
    entradaNombre->setStyleSheet(
        "background-color: #fff8dc;"
        "color: #000000;"
        "border: 2px solid #3b1a00;"
        "padding: 6px;"
        );

    btnRegistrar = new QPushButton("REGISTRAR Y COMENZAR");
    btnRegistrar->setFont(f);
    btnRegistrar->setStyleSheet(
        "QPushButton {"
        " background-color: qlineargradient(spread:pad, x1:0, y1:0, x2:0, y2:1,"
        " stop:0 #f6c350, stop:1 #a25b1f);"
        " color: #fff8dc;"
        " border: 4px solid #3b1a00;"
        " border-radius: 6px;"
        " font-family: 'Press Start 2P';"
        " font-size: 8px;"
        " font-weight: bold;"
        " padding: 6px;"
        " text-align: center;"
        "}"
        "QPushButton:hover {"
        " background-color: qlineargradient(spread:pad, x1:0, y1:0, x2:0, y2:1,"
        " stop:0 #ffd36f, stop:1 #c26d26);"
        " color: #ffffff;"
        "}"
        "QPushButton:pressed {"
        " background-color: qlineargradient(spread:pad, x1:0, y1:0, x2:0, y2:1,"
        " stop:0 #dca43a, stop:1 #8a4a18);"
        "}"
        );

    btnVolver = new QPushButton("VOLVER");
    btnVolver->setFont(f);
    btnVolver->setStyleSheet(
        "QPushButton {"
        " background-color: qlineargradient(spread:pad, x1:0, y1:0, x2:0, y2:1,"
        " stop:0 #f6c350, stop:1 #a25b1f);"
        " color: #fff8dc;"
        " border: 4px solid #3b1a00;"
        " border-radius: 6px;"
        " font-family: 'Press Start 2P';"
        " font-size: 8px;"
        " font-weight: bold;"
        " padding: 6px;"
        " text-align: center;"
        "}"
        "QPushButton:hover {"
        " background-color: qlineargradient(spread:pad, x1:0, y1:0, x2:0, y2:1,"
        " stop:0 #ffd36f, stop:1 #c26d26);"
        " color: #ffffff;"
        "}"
        "QPushButton:pressed {"
        " background-color: qlineargradient(spread:pad, x1:0, y1:0, x2:0, y2:1,"
        " stop:0 #dca43a, stop:1 #8a4a18);"
        "}"
        );

    lay->addWidget(lbl);
    lay->addWidget(entradaNombre);
    lay->addWidget(btnRegistrar);
    lay->addWidget(btnVolver);

    connect(btnRegistrar, &QPushButton::clicked, this, &RegistroUsuario::intentarRegistro);
    connect(btnVolver, &QPushButton::clicked, this, [this]() {
        reject();
    });
}

void RegistroUsuario::aplicarEstiloVentana() {
    setStyleSheet("QDialog { background-color: #a25b1f; }");
}

void RegistroUsuario::intentarRegistro() {
    QString nombre = entradaNombre->text().trimmed();
    if (nombre.isEmpty()) {
        QMessageBox::warning(this, "Error", "Ingrese un nombre válido.");
        return;
    }
    if (gestor->existeUsuario(nombre)) {
        QMessageBox::warning(this, "Error", "Este nombre ya está registrado.");
        return;
    }
    gestor->registrarUsuario(nombre);

    QDir dir("DatosJuego/" + nombre);
    if (!dir.exists()) dir.mkpath(".");

    emit usuarioCreado(nombre);
    accept();
}

