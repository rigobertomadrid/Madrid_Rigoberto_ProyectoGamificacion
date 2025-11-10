#include "GestorLogros.h"
#include <QDir>

GestorLogros::GestorLogros(const QString &nombreUsuario, QObject *parent)
    : QObject(parent), usuario(nombreUsuario)
{
    QDir().mkpath("DatosJuego/" + usuario);
    rutaArchivo = "DatosJuego/" + usuario + "/logros.dat";
    inicializarLogros();

    QFile file(rutaArchivo);
    if (!file.exists()) {
        guardar();
    }
    cargar();
}

void GestorLogros::inicializarLogros() {
    logros.clear();
    logros = {
        {"Ganar el Juego de Ciencia", "Completar con éxito el juego de Ciencia.", false, 20},
        {"Ganar el Juego de Política", "Completar con éxito el juego de Política.", false, 20},
        {"Ganar el Juego de Arte", "Completar con éxito el juego de Arte.", false, 20},
        {"Ganar el Juego de Historia", "Completar con éxito el juego de Historia.", false, 20},
        {"Acertar todas las preguntas de Emmanuel Kant", "Responder correctamente todas las preguntas de Kant.", false, 30},
        {"Acertar todas las preguntas de Rene Descartes", "Responder correctamente todas las preguntas de Descartes.", false, 30},
        {"Elegir un Bando", "Tomar posición entre Empirismo o Racionalismo.", false, 10},
        {"Ganar la Batalla Final", "Vencer al enemigo en la batalla final.", false, 40},
        {"Completar los 4 corazones", "Llenar por completo la barra de corazones.", false, 25}
    };
}

void GestorLogros::cargar() {
    QFile file(rutaArchivo);
    if (!file.exists()) {
        guardar();
        return;
    }

    if (file.open(QIODevice::ReadOnly)) {
        QDataStream in(&file);
        for (int i = 0; i < logros.size() && !in.atEnd(); ++i) {
            bool estado;
            in >> estado;
            logros[i].completado = estado;
        }
        file.close();
    }
}

void GestorLogros::guardar() {
    QFile file(rutaArchivo);
    if (file.open(QIODevice::WriteOnly)) {
        QDataStream out(&file);
        for (const auto &l : logros)
            out << l.completado;
        file.close();
    }
}

void GestorLogros::marcarLogroCompletado(const QString &nombreLogro) {
    for (auto &l : logros) {
        if (l.nombre == nombreLogro && !l.completado) {
            l.completado = true;
            guardar();
            break;
        }
    }
}

QVector<Logro> GestorLogros::obtenerLista() const {
    return logros;
}

int GestorLogros::obtenerPuntajeTotal() const {
    int total = 0;
    for (const auto &l : logros)
        if (l.completado)
            total += l.puntos;
    return total;
}

QString GestorLogros::getUsuario() const {
    return usuario;
}
