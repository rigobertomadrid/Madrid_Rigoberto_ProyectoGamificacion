#ifndef JUEGOCAMBIOBANDOS_H
#define JUEGOCAMBIOBANDOS_H

#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsPixmapItem>
#include <QGraphicsTextItem>
#include <QImage>
#include <QFont>
#include <QTimer>
#include "VistaJuego.h"

class Jugador;
class VistaJuego;

class JuegoCambioBandos : public QGraphicsScene {
    Q_OBJECT
public:
    explicit JuegoCambioBandos(QGraphicsView *vista, Jugador *jugador, const QString &rutaFondo, const QString &rutaColision, QObject *parent = nullptr);
    void cargar();
    void entrar(const QPointF &posEntrada);

signals:
    void solicitarSalidaALobby();

protected:
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void actualizarProximidad();

private:
    void cargarFuente();

    QGraphicsView *v = nullptr;
    Jugador *j = nullptr;
    QString rf;
    QString rc;
    QGraphicsPixmapItem *fondo = nullptr;
    QImage colision;
    QFont fuentePixel;

    QRectF zonaEmpiristas;
    QRectF zonaRacionalistas;
    QRectF zonaSalida;

    QGraphicsTextItem *txtElegir = nullptr;
    QGraphicsTextItem *txtSalir  = nullptr;
    QTimer relojProximidad;

    bool bandoElegido = false;
};

#endif // JUEGOCAMBIOBANDOS_H
