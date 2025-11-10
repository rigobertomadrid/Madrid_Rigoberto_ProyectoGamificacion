#ifndef JUEGOHISTORIA_H
#define JUEGOHISTORIA_H

#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsPixmapItem>
#include <QGraphicsRectItem>
#include <QGraphicsTextItem>
#include <QImage>
#include <QFont>
#include <QTimer>

#include "ColaPreguntasHistoria.h"

class Jugador;

class JuegoHistoria : public QGraphicsScene {
    Q_OBJECT
public:
    explicit JuegoHistoria(QGraphicsView *vista, Jugador *jugador, const QString &rutaFondo, const QString &rutaColision, QObject *parent = nullptr);
    void cargar();
    void entrar(const QPointF &pos);

signals:
    void historiaCompletadaPerfecta();
    void solicitarSalidaAPuertas();

protected:
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void actualizarProximidad();

private:
    void cargarFuente();
    void crearPanelPreguntas();
    void cargarPreguntas();
    void mostrarPreguntaActual();
    void crearTroncos();
    void resetearTroncos();
    void actualizarPromptTalar();
    bool jugadorFrenteATronco(const QRectF &troncoRect) const;
    QString letraDesdeTroncoCercano() const;
    int indiceTroncoDesdeLetra(const QString &letra) const;
    void procesarRespuesta(const QString &letraElegida, bool correcta);
    void mostrarMensajeFinalEnPanel(bool gano);

    QGraphicsView *v = nullptr;
    Jugador *j = nullptr;
    QString rf;
    QString rc;
    QGraphicsPixmapItem *fondo = nullptr;
    QImage colision;
    QFont fuentePixel;

    QGraphicsRectItem *panel = nullptr;
    QGraphicsTextItem *txtPregunta = nullptr;
    QGraphicsTextItem *txtOpciones = nullptr;
    QRectF panelRect;

    ColaPreguntasHistoria cola;
    int preguntasRespondidas = 0;
    int aciertos = 0;
    bool puedeResponder = true;
    bool juegoTerminado = false;

    QGraphicsPixmapItem *troncoA = nullptr;
    QGraphicsPixmapItem *troncoB = nullptr;
    QGraphicsPixmapItem *troncoC = nullptr;
    QGraphicsPixmapItem *troncoD = nullptr;

    const QString rutaTroncoNormal = ":/Images/MiniJuegoHistoria/Tronco.png";
    const QString rutaTroncoCortadoDer = ":/Images/MiniJuegoHistoria/TroncoCortadoDerecha.png";
    const QString rutaTroncoCortadoIzq = ":/Images/MiniJuegoHistoria/TroncoCortadoIzquierda.png";
    const QString rutaTroncoHacha = ":/Images/MiniJuegoHistoria/TroncoHacha.png";

    QGraphicsTextItem *txtTalar = nullptr;
    QGraphicsTextItem *txtSalir = nullptr;
    QRectF zonaSalida;
    QTimer relojProximidad;
};

#endif // JUEGOHISTORIA_H
