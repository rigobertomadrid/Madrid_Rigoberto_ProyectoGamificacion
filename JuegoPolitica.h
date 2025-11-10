#ifndef JUEGOPOLITICA_H
#define JUEGOPOLITICA_H

#include "ColaPreguntasPolitica.h"
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsPixmapItem>
#include <QGraphicsPathItem>
#include <QImage>
#include <QFont>
#include <QPointF>
#include <QTimer>
#include <QString>

class Jugador;

class JuegoPolitica : public QGraphicsScene
{
    Q_OBJECT
public:
    explicit JuegoPolitica(QGraphicsView *vista, Jugador *jugador, const QString &rutaFondo, const QString &rutaColision, QObject *parent = nullptr);
    void cargar();
    void entrar(const QPointF &pos);

protected:
    void keyPressEvent(QKeyEvent *event) override;

signals:
    void politicaCompletadaPerfecta();
    void solicitarSalidaAPuertas();

private slots:
    void onDisparoArco(const QPointF &pSalida);
    void avanzarFlecha();

private:
    void cargarFuente();
    void crearDianas();
    void crearPanelPreguntasPolitica();
    void cargarPreguntas();
    void mostrarPreguntaActual();
    void procesarRespuesta(const QString &letraElegida, bool correcta);
    void prepararSiguientePregunta();
    void resetearDianas();
    void mostrarMensajeFinalEnPanel(bool gano);
    QString letraDesdeDiana(QGraphicsPixmapItem *d) const;
    QGraphicsPixmapItem* dianaDesdeX(qreal xFlecha);

    QGraphicsView *v = nullptr;
    Jugador *j = nullptr;
    QString rf;
    QString rc;
    QGraphicsPixmapItem *fondo = nullptr;
    QImage colision;
    QFont fuentePixel;

    QGraphicsPixmapItem *dianaA = nullptr;
    QGraphicsPixmapItem *dianaB = nullptr;
    QGraphicsPixmapItem *dianaC = nullptr;
    QGraphicsPixmapItem *dianaD = nullptr;
    QString rutaDianaNormal = ":/Images/MiniJuegoPolitica/CirculoDiana.png";
    QString rutaDianaRota = ":/Images/MiniJuegoPolitica/CirculoDianaQuebrado.png";

    QGraphicsPixmapItem *flechaItem = nullptr;
    QGraphicsPixmapItem *dianaObjetivo = nullptr;
    QTimer timerFlecha;
    QPointF velFlecha;
    bool flechaEnVuelo = false;
    qreal xFlechaFijo = 0.0;

    ColaPreguntasPolitica cola;
    QGraphicsPathItem *panelPreg = nullptr;
    QGraphicsTextItem *txtPregunta = nullptr;
    QGraphicsTextItem *txtOpciones = nullptr;
    bool disparoPermitido = true;

    QRectF panelRect;
    int aciertos = 0;
    int respondidas = 0;

    QRectF zonaSalida;
    QGraphicsTextItem *txtSalir = nullptr;
    QTimer relojProximidad;
    void actualizarProximidad();

    bool juegoTerminado = false;
};

#endif // JUEGOPOLITICA_H
