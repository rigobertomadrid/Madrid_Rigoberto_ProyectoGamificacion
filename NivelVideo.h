#ifndef NIVELVIDEO_H
#define NIVELVIDEO_H

#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsPixmapItem>
#include <QGraphicsTextItem>
#include <QImage>
#include <QFont>
#include <QTimer>

class Jugador;

class NivelVideo : public QGraphicsScene {
    Q_OBJECT
public:
    explicit NivelVideo(QGraphicsView *vista, Jugador *jugador,
                        const QString &rutaFondo,
                        const QString &rutaColision,
                        QObject *parent = nullptr);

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

    QRectF zonaTelevisor;
    QRectF zonaSalida;

    QGraphicsTextItem *txtInteraccion = nullptr;
    QTimer relojProximidad;
};

#endif // NIVELVIDEO_H

