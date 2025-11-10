#ifndef JUEGOLABRENE_H
#define JUEGOLABRENE_H

#include <QGraphicsScene>
#include <QTimer>
#include <QVector>
#include <QImage>
#include <QFont>

class QGraphicsView;
class QGraphicsPixmapItem;
class QGraphicsRectItem;
class QGraphicsTextItem;
class QGraphicsSceneMouseEvent;
class QKeyEvent;
class Jugador;

struct PreguntaRene {
    QString texto;
    QString opA, opB, opC, opD;
    int indiceCorrecta;
};

class JuegoLabRene : public QGraphicsScene
{
    Q_OBJECT
public:
    explicit JuegoLabRene(QGraphicsView *vista,
                          Jugador *jugador,
                          const QString &rutaFondo,
                          const QString &rutaColision,
                          QObject *parent = nullptr);

    void cargar();
    void entrar(const QPointF &posJugadorPuerta);

signals:
    void juegoCompletado(bool perfecto);
    void solicitarSalidaALobby();

protected:
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void actualizarProximidad();
    void actualizarAnimRene();

private:
    void prepararMascara();
    void crearPanelPregunta();
    void crearNPCyMesas();
    void cargarPreguntas();
    void mostrarPreguntaActual();
    void procesarRespuestaMesa(int indiceMesa);

    bool jugadorCercaDeRene() const;
    QGraphicsPixmapItem *mesaCercana() const;
    int indiceMesaPorItem(QGraphicsPixmapItem *item) const;

    void mostrarPrompt(const QString &texto, const QRectF &referencia);
    void ocultarPrompt();

private:
    // Referencias externas
    QGraphicsView *v = nullptr;
    Jugador       *j = nullptr;
    QString rf, rc;

    // Gráficos básicos
    QImage              colision;
    QGraphicsPixmapItem *fondoItem = nullptr;

    // Fuente tipo pixel
    QFont fuentePixel;

    // NPC René Descartes
    QGraphicsPixmapItem *reneItem = nullptr;
    QVector<QPixmap>     framesReneIdle;
    int                  indiceFrameRene = 0;
    QTimer               relojAnimRene;

    // Mesas / objetos (puntos de respuesta)
    QGraphicsPixmapItem *mesaA = nullptr;
    QGraphicsPixmapItem *mesaB = nullptr;
    QGraphicsPixmapItem *mesaC = nullptr;
    QGraphicsPixmapItem *mesaD = nullptr;

    // Panel superior
    QGraphicsRectItem *panel        = nullptr;
    QGraphicsTextItem *txtNombre    = nullptr;
    QGraphicsTextItem *txtPregunta  = nullptr;
    QGraphicsTextItem *txtOpciones[4] = {nullptr, nullptr, nullptr, nullptr};
    QRectF            panelRect;
    bool              panelVisible  = false;

    // Prompt "[E] - HABLAR", "[R] - RESPONDER ..."
    QGraphicsTextItem *txtPrompt = nullptr;
    QTimer             relojProximidadLocal;

    // Lógica de preguntas
    QVector<PreguntaRene> preguntas;
    int   indicePreguntaActual = 0;  // 0..4
    bool  preguntaActiva        = false;
    bool  puedeResponder        = false;
    int   respuestasCorrectas   = 0;
    bool  juegoTerminado        = false;

    // Nombres fijos de las mesas
    QString etiquetaMesa[4] = {
        "Mesa A: La evidencia",
        "Mesa B: El analisis",
        "Mesa C: La sintesis",
        "Mesa D: La enumeracion"
    };

    QRectF zonaPuerta;

};

#endif // JUEGOLABRENE_H
