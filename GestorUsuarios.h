#ifndef GESTORUSUARIOS_H
#define GESTORUSUARIOS_H

#include "Usuario.h"
#include <QList>
#include <QString>

class GestorUsuarios {
public:
    GestorUsuarios();

    bool registrarUsuario(const QString &nombre);
    bool existeUsuario(const QString &nombre) const;
    QList<Usuario> obtenerUsuarios() const;

    void guardar() const;
    void cargar();

private:
    QList<Usuario> usuarios;
    QString archivo;
};

#endif // GESTORUSUARIOS_H
