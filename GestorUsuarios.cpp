#include "GestorUsuarios.h"
#include <QFile>
#include <QDir>
#include <QDataStream>

GestorUsuarios::GestorUsuarios() {
    QDir dir("DatosJuego");
    if (!dir.exists())
        dir.mkpath(".");

    archivo = "DatosJuego/usuarios.dat";
    cargar();
}

bool GestorUsuarios::registrarUsuario(const QString &nombre) {
    if (existeUsuario(nombre))
        return false;

    usuarios.append(Usuario(nombre));
    guardar();
    return true;
}

bool GestorUsuarios::existeUsuario(const QString &nombre) const {
    for (const Usuario &u : usuarios)
        if (u.nombre == nombre)
            return true;
    return false;
}

QList<Usuario> GestorUsuarios::obtenerUsuarios() const {
    return usuarios;
}

void GestorUsuarios::guardar() const {
    QFile f(archivo);
    if (!f.open(QIODevice::WriteOnly))
        return;

    QDataStream out(&f);
    out.setVersion(QDataStream::Qt_6_5);

    out << quint32(usuarios.size());
    for (const Usuario &u : usuarios)
        out << u.nombre << u.puntaje;

    f.close();
}

void GestorUsuarios::cargar() {
    usuarios.clear();

    QFile f(archivo);
    if (!f.open(QIODevice::ReadOnly))
        return;

    QDataStream in(&f);
    in.setVersion(QDataStream::Qt_6_5);

    quint32 n = 0;
    in >> n;

    for (quint32 i = 0; i < n; ++i) {
        QString nombre;
        int puntaje = 0;
        in >> nombre >> puntaje;
        usuarios.append(Usuario(nombre, puntaje));
    }

    f.close();
}
