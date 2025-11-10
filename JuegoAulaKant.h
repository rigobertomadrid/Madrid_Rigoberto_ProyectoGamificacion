#ifndef JUEGOAULAKANT_H
#define JUEGOAULAKANT_H

#include <QGraphicsScene>
#include <QTimer>
#include <QVector>
#include <QImage>
#include <QPixmap>
#include <QFont>

class QGraphicsView;
class QGraphicsPixmapItem;
class QGraphicsRectItem;
class QGraphicsTextItem;
class QGraphicsSceneMouseEvent;
class QKeyEvent;
class Jugador;

struct PreguntaKant {
    QString texto;
    QString opA, opB, opC, opD;
    QString letraCorrecta;
    int indicePista;       // 1..6  (para saber qué objeto corresponde)
};

class JuegoAulaKant : public QGraphicsScene
{
    Q_OBJECT
public:
    explicit JuegoAulaKant(QGraphicsView *vista,
                           Jugador *jugador,
                           const QString &rutaFondo,
                           const QString &rutaColision,
                           QObject *parent = nullptr);

    void cargar();
    void entrar(const QPointF &posJugadorPuerta);

signals:
    void juegoCompletado(bool perfecto);
    void solicitarSalidaALobby();      // para volver al lobby

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void actualizarProximidad();
    void actualizarAnimKant();

private:
    void prepararMascara();
    void crearPanelPregunta();
    void crearNPCyObjetos();
    void cargarPreguntas();
    void mostrarPreguntaActual();
    void procesarRespuesta(const QString &letra);

    void mostrarPrompt(const QString &texto, const QRectF &referencia);
    void ocultarPrompt();

    void abrirImagenModal(const QString &ruta);
    void cerrarImagenModal();

    QGraphicsPixmapItem *objetoInteractivoCercano() const;
    bool jugadorCercaDeKant() const;

private:
    QGraphicsView *v = nullptr;
    Jugador       *j = nullptr;
    QString rf, rc;
    QImage colision;
    QGraphicsPixmapItem *fondoItem = nullptr;
    QFont fuentePixel;

    // NPC Kant
    QGraphicsPixmapItem *kantItem = nullptr;
    QVector<QPixmap>     framesKantIdle;
    int                  indiceFrameKant = 0;
    QTimer               relojAnimKant;

    // Objetos interactivos
    QGraphicsPixmapItem *libroPura      = nullptr;   // mesa izquierda
    QGraphicsPixmapItem *libroPractica  = nullptr;   // mesa derecha
    QGraphicsPixmapItem *palmeraIzq     = nullptr;
    QGraphicsPixmapItem *palmeraDer     = nullptr;
    QGraphicsPixmapItem *pinturaDino    = nullptr;
    QGraphicsPixmapItem *pinturaSistema = nullptr;
    QGraphicsPixmapItem *libreroIzq     = nullptr;
    QGraphicsPixmapItem *libreroDer     = nullptr;

    struct ObjetoPista {
        int indicePista;                  // 1..6
        QGraphicsPixmapItem *item = nullptr;
    };
    QVector<ObjetoPista> objetosPista;    // palmeras, libreros, cuadros

    // Panel superior de pregunta
    QGraphicsRectItem *panel       = nullptr;
    QGraphicsTextItem *txtPregunta = nullptr;
    QGraphicsTextItem *txtNombreKant = nullptr;
    QGraphicsTextItem *txtOpciones[4] = {nullptr,nullptr,nullptr,nullptr};
    QRectF            panelRect;
    bool              panelVisible = false;

    // Prompt tipo "[E] - HABLAR" o "[R] - VER"
    QGraphicsTextItem *txtPrompt = nullptr;
    QTimer             relojProximidadLocal;

    // Modal para libro / respuestas (fondo borroso)
    QGraphicsRectItem   *overlayRect   = nullptr;
    QGraphicsPixmapItem *overlayImagen = nullptr;
    bool                 overlayActiva = false;

    // Lógica de preguntas
    QVector<PreguntaKant> preguntas;
    int   indicePreguntaActual = 0;   // 0..5
    bool  preguntaActiva        = false;
    bool  puedeResponder        = false;
    bool  pistaVista            = false;
    int   respuestasCorrectas   = 0;

    bool  juegoTerminado        = false;
    QRectF zonaPuertaSalida;
};


#endif // JUEGOAULAKANT_H
