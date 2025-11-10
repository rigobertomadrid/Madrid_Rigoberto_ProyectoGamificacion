#ifndef MENUPRINCIPAL_H
#define MENUPRINCIPAL_H

#include <QWidget>
#include <QPushButton>
#include "GestorUsuarios.h"
#include "RegistroUsuario.h"
#include "LoginUsuario.h"
#include "VentanaTablero.h"

class MenuPrincipal : public QWidget {
    Q_OBJECT

public:
    explicit MenuPrincipal(QWidget *parent = nullptr);

signals:
    void solicitarInicio(const QString &usuario);
    void verPerfil();
    void verTablero();

private:
    QPushButton *btnIniciarSesion;
    QPushButton *btnRegistrar;
    QPushButton *btnTablero;
    QPushButton *btnSalir;
    GestorUsuarios gestor;
    void configurarBoton(QPushButton *boton, const QString &texto, int y);
};

#endif // MENUPRINCIPAL_H
