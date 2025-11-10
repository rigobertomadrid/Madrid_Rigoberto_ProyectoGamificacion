#include "mainwindow.h"

#include <QApplication>
#include "MenuPrincipal.h"
#include "VistaJuego.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    MenuPrincipal menu;
    VistaJuego juego;

    QObject::connect(&menu, &MenuPrincipal::solicitarInicio, [&menu, &juego](const QString &nombreUsuario) {
        juego.setNombreUsuario(nombreUsuario);

        menu.hide();
        juego.show();
    });

    QObject::connect(&juego, &VistaJuego::salirAlMenuPrincipal, [&menu, &juego]() {
        juego.hide();
        menu.show();
    });

    menu.show();
    return app.exec();
}
