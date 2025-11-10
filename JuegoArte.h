#ifndef JUEGOARTE_H
#define JUEGOARTE_H

#include "ColaPreguntasArte.h"
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsPixmapItem>
#include <QGraphicsPathItem>
#include <QGraphicsTextItem>
#include <QImage>
#include <QFont>
#include <QTimer>

class Jugador;

class JuegoArte : public QGraphicsScene {
    Q_OBJECT
public:
    explicit JuegoArte(QGraphicsView *vista, Jugador *jugador, const QString &rutaFondo, const QString &rutaColision, QObject *parent = nullptr);
    void cargar();
    void entrar(const QPointF &pos);
    void procesarRespuesta(const QString &letraElegida, bool correcta);

signals:
    void arteCompletadaPerfecta();
    void solicitarSalidaAPuertas();

protected:
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void onTimerSecar();

private:
    void cargarFuente();
    void crearPanelPreguntasArte();
    void cargarPreguntas();
    void mostrarPreguntaActual();
    void crearCultivos();
    void mostrarCultivoCorrecto(int indiceCultivo);
    void mostrarCultivoSecoTemporal(int indiceCultivo);
    int indiceCultivoDesdeLetra(const QString &letra) const;
    void crearEtiquetasLetras();
    void crearPromptResponder();
    void actualizarPromptResponder();
    void actualizarProximidad();
    QString letraDesdeParcelaCercana() const;
    bool jugadorFrenteALetra(const QRectF &rectLetra) const;
    void limpiarCultivos();
    void mostrarMensajeFinalEnPanel(bool gano);

    QGraphicsView *v = nullptr;
    Jugador *j = nullptr;
    QString rf;
    QString rc;
    QGraphicsPixmapItem *fondo = nullptr;
    QImage colision;
    QFont fuentePixel;

    QGraphicsPathItem *panelPreg = nullptr;
    QGraphicsTextItem *txtPregunta = nullptr;
    QGraphicsTextItem *txtOpciones = nullptr;
    QRectF panelRect;

    ColaPreguntasArte cola;

    QGraphicsPixmapItem *cultivos[4] = {nullptr, nullptr, nullptr, nullptr};
    QString rutasPlanta[4] = {
        ":/Images/MiniJuegoArte/Cebolla.png",
        ":/Images/MiniJuegoArte/Papa.png",
        ":/Images/MiniJuegoArte/Lechuga.png",
        ":/Images/MiniJuegoArte/Trigo.png"
    };
    QString rutasPlantaSeca[4] = {
        ":/Images/MiniJuegoArte/CebollaSecas.png",
        ":/Images/MiniJuegoArte/PapaSeca.png",
        ":/Images/MiniJuegoArte/LechugaSeca.png",
        ":/Images/MiniJuegoArte/TrigoSeco.png"
    };

    QGraphicsTextItem *lblA = nullptr;
    QGraphicsTextItem *lblB = nullptr;
    QGraphicsTextItem *lblC = nullptr;
    QGraphicsTextItem *lblD = nullptr;

    QGraphicsTextItem *txtResponder = nullptr;
    QTimer relojResponder;

    QGraphicsTextItem *txtSalir = nullptr;
    QTimer relojProximidad;
    QRectF zonaSalida;
    bool juegoTerminado = false;

    int preguntasRespondidas = 0;
    int aciertos = 0;
    bool puedeResponder = true;

    QTimer timerSeca;
    int indiceCultivoSecandose = -1;
};

#endif // JUEGOARTE_H
