#include "MenuPrincipal.h"
#include <QApplication>
#include <QPalette>
#include <QPixmap>
#include <QFontDatabase>

MenuPrincipal::MenuPrincipal(QWidget *parent) : QWidget(parent) {
    setWindowTitle("Proyecto Gamificación");

    QPixmap fondo(":/Images/FondoMenu.png");
    setFixedSize(fondo.size());
    QPalette pal = palette();
    pal.setBrush(QPalette::Window, QBrush(fondo));
    setPalette(pal);
    setAutoFillBackground(true);

    int id = QFontDatabase::addApplicationFont(":/Fonts/PressStart2P-Regular.ttf");
    QString family = QFontDatabase::applicationFontFamilies(id).value(0);
    QFont f(family, 10, QFont::Bold);
    setFont(f);

    btnIniciarSesion = new QPushButton(this);
    btnRegistrar = new QPushButton(this);
    btnTablero = new QPushButton(this);
    btnSalir = new QPushButton(this);

    configurarBoton(btnIniciarSesion, "INICIAR SESION", height() / 2 - 100);
    configurarBoton(btnRegistrar, "REGISTRAR USUARIO", height() / 2 - 20);
    configurarBoton(btnTablero, "TABLERO DEL CONOCIMIENTO", height() / 2 + 60);
    configurarBoton(btnSalir, "SALIR", height() / 2 + 140);

    connect(btnIniciarSesion, &QPushButton::clicked, this, [this]{
        hide();
        LoginUsuario login(&gestor, this);
        connect(&login, &LoginUsuario::usuarioSeleccionado, this, [this](const QString &nombre){
            emit solicitarInicio(nombre);
            close();
        });

        if (login.exec() == QDialog::Rejected) {
            show();
        }
    });

    connect(btnRegistrar, &QPushButton::clicked, this, [this]{
        hide();
        RegistroUsuario reg(&gestor, this);
        connect(&reg, &RegistroUsuario::usuarioCreado, this, [this](const QString &nombre){
            emit solicitarInicio(nombre);
            close();
        });

        if (reg.exec() == QDialog::Rejected) {
            show();
        }
    });

    connect(btnTablero, &QPushButton::clicked, this, [this]{
        hide();
        VentanaTablero tablero(&gestor, this);
        tablero.exec();
        show();
    });

    connect(btnSalir, &QPushButton::clicked, qApp, &QApplication::quit);
}

void MenuPrincipal::configurarBoton(QPushButton *boton, const QString &texto, int y) {
    boton->setText(texto);
    boton->setGeometry((width() - 360) / 2, y, 360, 55);
    boton->setFocusPolicy(Qt::NoFocus);
    boton->setCursor(Qt::PointingHandCursor);
    boton->setStyleSheet(
        "QPushButton {"
        " background-color: qlineargradient(spread:pad, x1:0, y1:0, x2:0, y2:1,"
        " stop:0 #f6c350, stop:1 #a25b1f);"
        " color: #fff8dc;"
        " border: 4px solid #3b1a00;"
        " border-radius: 6px;"
        " font-family: 'Press Start 2P';"
        " font-size: 10px;"
        " font-weight: bold;"
        " letter-spacing: 1.5px;"
        " padding: 8px;"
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
}
