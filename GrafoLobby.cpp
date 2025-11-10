#include "GrafoLobby.h"
#include <QDebug>
#include <QtMath>

GrafoLobby::GrafoLobby()
{
    agregarNodo(Nodo::MapaCentral,   "Mapa Central",    QPointF(100, 640));
    agregarNodo(Nodo::Introduccion,  "Introducción",    QPointF(62,  539));
    agregarNodo(Nodo::RuletaSaber,   "Ruleta del Saber",QPointF(230, 470));
    agregarNodo(Nodo::CambioBandos,  "Cambio de Bando", QPointF(448, 361));
    agregarNodo(Nodo::BatallaFinal,  "Batalla Final",   QPointF(565, 255));
    agregarNodo(Nodo::AulaKant,      "Aula Kant",       QPointF(241, 117));
    agregarNodo(Nodo::LabRene,       "Lab René",        QPointF(221, 296));
    agregarNodo(Nodo::SalidaFinal,   "Salida Final",    QPointF(733, 436));

    agregarArista(Nodo::MapaCentral, Nodo::Introduccion);
    agregarArista(Nodo::MapaCentral, Nodo::RuletaSaber);
    agregarArista(Nodo::MapaCentral, Nodo::CambioBandos);
    agregarArista(Nodo::MapaCentral, Nodo::BatallaFinal);
    agregarArista(Nodo::MapaCentral, Nodo::AulaKant);
    agregarArista(Nodo::MapaCentral, Nodo::LabRene);
    agregarArista(Nodo::MapaCentral, Nodo::SalidaFinal);

    agregarArista(Nodo::Introduccion, Nodo::RuletaSaber);
    agregarArista(Nodo::RuletaSaber, Nodo::CambioBandos);
    agregarArista(Nodo::CambioBandos, Nodo::BatallaFinal);
    agregarArista(Nodo::AulaKant, Nodo::LabRene);
}

void GrafoLobby::agregarNodo(GrafoLobby::Nodo n, const QString &nombre, const QPointF &pos)
{
    DatosNodo d;
    d.nombre = nombre;
    d.posicion = pos;
    datos.insert(n, d);
    if (!adyacencia.contains(n))
        adyacencia.insert(n, QList<Nodo>());
}

void GrafoLobby::agregarArista(GrafoLobby::Nodo a, GrafoLobby::Nodo b)
{
    if (!adyacencia.contains(a))
        adyacencia.insert(a, QList<Nodo>());
    if (!adyacencia.contains(b))
        adyacencia.insert(b, QList<Nodo>());

    if (!adyacencia[a].contains(b))
        adyacencia[a].append(b);
    if (!adyacencia[b].contains(a))
        adyacencia[b].append(a);
}

QString GrafoLobby::descripcion() const
{
    QString texto;
    texto += "Grafo no dirigido de zonas del juego:\n\n";

    auto it = adyacencia.constBegin();
    while (it != adyacencia.constEnd()) {
        Nodo nodo = it.key();
        const QList<Nodo> &vecinos = it.value();

        texto += nombreDe(nodo) + " -> { ";
        QStringList listaVecinos;
        for (Nodo v : vecinos) {
            listaVecinos << nombreDe(v);
        }
        texto += listaVecinos.join(", ");
        texto += " }\n";

        ++it;
    }

    return texto;
}

void GrafoLobby::imprimirEnConsola() const
{
    qDebug().noquote() << descripcion();
}

QList<GrafoLobby::Nodo> GrafoLobby::obtenerNodos() const
{
    return datos.keys();
}

QList<QPair<GrafoLobby::Nodo, GrafoLobby::Nodo>> GrafoLobby::obtenerAristas() const
{
    QList<QPair<Nodo, Nodo>> resultado;

    auto it = adyacencia.constBegin();
    while (it != adyacencia.constEnd()) {
        Nodo a = it.key();
        const QList<Nodo> &vecinos = it.value();
        for (Nodo b : vecinos) {
            if (static_cast<int>(a) < static_cast<int>(b)) {
                resultado.append(qMakePair(a, b));
            }
        }
        ++it;
    }

    return resultado;
}

QList<GrafoLobby::Nodo> GrafoLobby::vecinosDe(GrafoLobby::Nodo n) const
{
    return adyacencia.value(n);
}

bool GrafoLobby::contieneNodo(GrafoLobby::Nodo n) const
{
    return datos.contains(n);
}

bool GrafoLobby::estanConectados(GrafoLobby::Nodo a, GrafoLobby::Nodo b) const
{
    if (!adyacencia.contains(a))
        return false;
    return adyacencia[a].contains(b);
}

int GrafoLobby::gradoDe(GrafoLobby::Nodo n) const
{
    return adyacencia.value(n).size();
}

QPointF GrafoLobby::posicionDe(GrafoLobby::Nodo n) const
{
    if (!datos.contains(n))
        return QPointF();
    return datos.value(n).posicion;
}

QString GrafoLobby::nombreDe(GrafoLobby::Nodo n) const
{
    if (!datos.contains(n))
        return QStringLiteral("Desconocido");
    return datos.value(n).nombre;
}

void GrafoLobby::dibujarAristas(QPainter &painter) const
{
    QPen pen;
    pen.setWidth(2);
    painter.save();
    painter.setPen(pen);

    auto listaAristas = obtenerAristas();
    for (const QPair<Nodo, Nodo> &par : listaAristas) {
        QPointF a = posicionDe(par.first);
        QPointF b = posicionDe(par.second);
        painter.drawLine(a, b);
    }

    painter.restore();
}

void GrafoLobby::dibujarNodo(QPainter &painter, GrafoLobby::Nodo n, qreal radioNodo) const
{
    if (!datos.contains(n))
        return;

    const DatosNodo &d = datos[n];
    QPointF c = d.posicion;

    painter.save();

    QBrush brush(QColor(255, 248, 220));
    QPen pen(Qt::black);
    pen.setWidth(2);

    painter.setBrush(brush);
    painter.setPen(pen);
    painter.drawEllipse(c, radioNodo, radioNodo);

    QRectF rectTexto(c.x() - 70, c.y() - radioNodo - 24, 140, 20);
    QFont font = painter.font();
    font.setPointSize(font.pointSize() + 1);
    painter.setFont(font);
    painter.drawText(rectTexto, Qt::AlignCenter, d.nombre);

    painter.restore();
}

void GrafoLobby::dibujar(QPainter &painter, qreal radioNodo) const
{
    dibujarAristas(painter);
    QList<Nodo> listaNodos = obtenerNodos();
    for (Nodo n : listaNodos) {
        dibujarNodo(painter, n, radioNodo);
    }
}
