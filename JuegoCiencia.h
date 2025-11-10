#ifndef JUEGOCIENCIA_H
#define JUEGOCIENCIA_H

#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsPixmapItem>
#include <QGraphicsTextItem>
#include <QImage>
#include <QFont>
#include <QTimer>
#include "ColaPreguntasCiencia.h"

class Jugador;

class JuegoCiencia : public QGraphicsScene {
    Q_OBJECT
public:
    explicit JuegoCiencia(QGraphicsView* vista, Jugador* jugador, const QString& rutaFondo, const QString& rutaColision, QObject* parent=nullptr);
    void cargar();
    void entrar(const QPointF& pos);
    void siguientePregunta();

signals:
    void cienciaCompletadaPerfecta();
    void solicitarSalidaAPuertas();

protected:
    void keyPressEvent(QKeyEvent *event) override;

private:
    void crearPanelPreguntas();
    void cargarPreguntas();
    void mostrarPreguntaActual();
    void colocarOpcionesPrimera();
    void colocarOpcionesSegunda();
    void colocarOpcionesTercera();
    void colocarOpcionesCuarta();
    void colocarOpcionesQuinta();
    void crearMesasIniciales();
    void crearPromptResponder();
    void actualizarPromptResponder();
    void cargarFuente();
    void marcarRespuesta(const QString& letraElegida, bool correcta);
    void colocarPiezaEspada();
    void limpiarMesas();
    void cambiarAPregunta(int siguiente);
    void mostrarMensajeFinalEnPanel(bool gano);
    void actualizarProximidad();

    QString letraDesdeMesaCercana() const;
    bool jugadorFrenteAMesa(const QRectF& mesaRect) const;

    QGraphicsView* v;
    Jugador* j;
    QString rf;
    QString rc;
    QGraphicsPixmapItem* fondo = nullptr;
    QImage colision;
    QFont fuentePixel;

    ColaPreguntasCiencia cola;

    QGraphicsRectItem* panel = nullptr;
    QGraphicsTextItem* txtPregunta = nullptr;
    QGraphicsTextItem* txtOpciones = nullptr;

    QGraphicsPixmapItem* mesaA = nullptr;
    QGraphicsPixmapItem* mesaB = nullptr;
    QGraphicsPixmapItem* mesaC = nullptr;
    QGraphicsPixmapItem* mesaD = nullptr;

    QGraphicsTextItem* txtResponder = nullptr;
    QTimer relojResponder;

    QGraphicsPixmapItem* espadaYunque = nullptr;
    int partesColocadas = 0;
    int aciertosSeguidos = 0;

    QGraphicsTextItem* txtSalir = nullptr;
    QTimer relojProximidad;
    QRectF zonaSalida;
    bool juegoTerminado = false;
};

#endif // JUEGOCIENCIA_H
