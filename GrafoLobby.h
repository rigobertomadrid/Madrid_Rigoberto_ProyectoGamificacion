#ifndef GRAFOLOBBY_H
#define GRAFOLOBBY_H

#include <QMap>
#include <QList>
#include <QString>
#include <QPointF>
#include <QPair>
#include <QPainter>

class GrafoLobby
{
public:
    enum class Nodo {
        MapaCentral,
        Introduccion,
        RuletaSaber,
        CambioBandos,
        BatallaFinal,
        AulaKant,
        LabRene,
        SalidaFinal
    };

    GrafoLobby();

    QString descripcion() const;
    void imprimirEnConsola() const;

    QList<Nodo> obtenerNodos() const;
    QList<QPair<Nodo, Nodo>> obtenerAristas() const;
    QList<Nodo> vecinosDe(Nodo n) const;
    bool contieneNodo(Nodo n) const;
    bool estanConectados(Nodo a, Nodo b) const;
    int gradoDe(Nodo n) const;

    QPointF posicionDe(Nodo n) const;
    QString nombreDe(Nodo n) const;

    void dibujar(QPainter &painter, qreal radioNodo = 18.0) const;
    void dibujarNodo(QPainter &painter, Nodo n, qreal radioNodo = 18.0) const;
    void dibujarAristas(QPainter &painter) const;

private:
    struct DatosNodo {
        QString nombre;
        QPointF posicion;
    };

    QMap<Nodo, DatosNodo> datos;
    QMap<Nodo, QList<Nodo>> adyacencia;

    void agregarNodo(Nodo n, const QString &nombre, const QPointF &pos);
    void agregarArista(Nodo a, Nodo b);
};

#endif // GRAFOLOBBY_H
