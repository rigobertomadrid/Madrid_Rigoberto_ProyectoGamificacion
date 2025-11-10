#ifndef USUARIO_H
#define USUARIO_H

#include <QString>

class Usuario {
public:
    QString nombre;
    int puntaje = 0;

    Usuario() {}
    Usuario(const QString &n, int p = 0) : nombre(n), puntaje(p) {}
};

#endif // USUARIO_H
