#include "LoginUsuario.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QFontDatabase>

LoginUsuario::LoginUsuario(GestorUsuarios *gestorUsuarios, QWidget *parent)
    : QDialog(parent), gestor(gestorUsuarios)
{
    setWindowTitle("Iniciar sesión");
    setFixedSize(360, 200);
    aplicarEstiloVentana();

    int id = QFontDatabase::addApplicationFont(":/Fonts/PressStart2P-Regular.ttf");
    QString family = QFontDatabase::applicationFontFamilies(id).value(0);
    QFont f(family, 8);

    QVBoxLayout *lay = new QVBoxLayout(this);
    QLabel *lbl = new QLabel("Seleccione su usuario:");
    lbl->setFont(f);
    lbl->setStyleSheet("color: #fff8dc;");

    comboUsuarios = new QComboBox();
    comboUsuarios->setFont(f);
    comboUsuarios->setStyleSheet(
        "background-color: #fff8dc;"
        "color: #000000;"
        "border: 2px solid #3b1a00;"
        "padding: 6px;"
        );

    btnEntrar = new QPushButton("ENTRAR AL JUEGO");
    btnEntrar->setFont(f);
    btnEntrar->setStyleSheet(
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

    QList<Usuario> lista = gestor->obtenerUsuarios();
    for (const Usuario &u : lista)
        comboUsuarios->addItem(u.nombre);

    lay->addWidget(lbl);
    lay->addWidget(comboUsuarios);
    lay->addWidget(btnEntrar);
    lay->addWidget(btnVolver);

    connect(btnEntrar, &QPushButton::clicked, this, &LoginUsuario::intentarLogin);
    connect(btnVolver, &QPushButton::clicked, this, [this]() {
        reject();
    });
}

void LoginUsuario::aplicarEstiloVentana() {
    setStyleSheet("QDialog { background-color: #a25b1f; }");
}

void LoginUsuario::intentarLogin() {
    QString nombre = comboUsuarios->currentText();
    if (nombre.isEmpty()) {
        QMessageBox::warning(this, "Error", "No hay usuarios registrados.");
        return;
    }
    emit usuarioSeleccionado(nombre);
    accept();
}

