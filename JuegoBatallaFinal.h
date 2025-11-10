#ifndef JUEGOBATALLAFINAL_H
#define JUEGOBATALLAFINAL_H

#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsPixmapItem>
#include <QGraphicsRectItem>
#include <QGraphicsTextItem>
#include <QGraphicsSceneMouseEvent>
#include <QKeyEvent>
#include <QImage>
#include <QFont>
#include <QTimer>
#include <QVector>
#include <QMediaPlayer>
#include <QAudioOutput>

#include "Jugador.h"

struct PreguntaBatallaFinal {
    QString enunciado;
    QString opA;
    QString opB;
    QString opC;
    QString opD;
    QString letraCorrecta;
};

class JuegoBatallaFinal : public QGraphicsScene {
    Q_OBJECT
public:
    explicit JuegoBatallaFinal(QGraphicsView *vista,
                               Jugador *jugador,
                               const QString &rutaFondo,
                               const QString &rutaColision,
                               QObject *parent = nullptr);

    void cargar();
    void entrar(const QPointF &posJugadorPuerta, int vidasJugadorInicial);

signals:
    void tiempoAgotado();
    void batallaTerminada(bool ganoJugador);
    void solicitarSalidaALobby();
    void jugadorPerdioVida();

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void actualizarCuentaAtras();
    void actualizarAtaqueEnemigo();
    void comprobarJugadorEnAlfombra();
    void actualizarAnimDerrota();

private:
    void cargarFuente();
    void crearPanel();
    void cargarPreguntas();
    void mostrarPreguntaActual();
    void procesarRespuesta(const QString &letraElegida); // letra "" = tiempo agotado
    void mostrarMensajeFinalEnPanel(bool gano);
    void actualizarTextoTimer();
    void prepararMascara();

    void prepararSpritesEnemigoYCorazones(int vidasJugadorInicial);
    void iniciarAtaqueEnemigo();
    void finalizarAtaqueEnemigo();
    void jugadorAtacaEnemigo();
    void quitarVidaEmpiristas();
    void quitarVidaRacionalistas();
    void terminarBatalla(bool ganoJugador);
    bool jugadorEsEmpirista() const;

    void iniciarSecuenciaDerrota(bool ganoJugador);
    void cargarAnimacionDerrota(bool ganoJugador);

    QGraphicsView *v = nullptr;
    Jugador *j = nullptr;
    QString rf;
    QString rc;

    QGraphicsPixmapItem *fondo = nullptr;
    QImage colision;
    QFont fuentePixel;

    QGraphicsRectItem *panel = nullptr;
    QGraphicsRectItem *panelTimer = nullptr;
    QGraphicsTextItem *txtPregunta = nullptr;
    QGraphicsTextItem *txtOpciones[4] = { nullptr, nullptr, nullptr, nullptr };
    QGraphicsTextItem *txtTimer = nullptr;
    QGraphicsTextItem *txtAtacar = nullptr;
    QRectF panelRect;

    QPointF centroAlfombraEmpiristas;
    QPointF centroAlfombraRacionalistas;

    QGraphicsPixmapItem *enemigoBatalla = nullptr;
    QVector<QPixmap> framesCaminarEnemigoIda;
    QVector<QPixmap> framesCaminarEnemigoVuelta;
    QVector<QPixmap> framesAtaqueEnemigo;
    int indiceFrameCaminarEnemigo = 0;
    int indiceFrameAtaqueEnemigo = 0;
    QPointF posInicialEnemigo;
    bool enemigoCaminando = false;
    bool enemigoAtacando = false;
    bool enemigoHaciaJugador = true;
    qreal velocidadEnemigo = 2.5;
    QPixmap frameQuietoEnemigo;

    QVector<PreguntaBatallaFinal> preguntas;
    int indicePregunta = 0;
    int preguntasRespondidas = 0;
    bool puedeResponder = false;
    bool juegoTerminado = false;

    QTimer relojCuentaAtras;
    int tiempoRestante = 10;

    QTimer relojEsperaJugador;

    QTimer relojAnimEnemigo;

    QVector<QGraphicsPixmapItem*> corazonesEmpiristas;
    QVector<QGraphicsPixmapItem*> corazonesRacionalistas;
    int vidasEmpiristas = 4;
    int vidasRacionalistas = 4;

    BandoJugador bandoJugadorAlEntrar = BandoJugador::Empirista;
    bool puedeAtacarJugador = false;
    bool esperandoJugadorParaPregunta = false;

    QMediaPlayer *playerVictoria = nullptr;
    QAudioOutput *audioVictoria  = nullptr;

    QGraphicsPixmapItem *spriteDerrota = nullptr;
    QVector<QPixmap> framesDerrota;
    int indiceFrameDerrota = 0;
    QTimer relojDerrota;

    bool resultadoFinalGanoJugador = false;
};

#endif // JUEGOBATALLAFINAL_H

