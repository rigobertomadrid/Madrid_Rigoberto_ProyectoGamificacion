#ifndef JUGADOR_H
#define JUGADOR_H

#include <QGraphicsPixmapItem>
#include <QImage>
#include <QTimer>
#include <QSet>
#include <QMap>
#include <QVector>

enum class Direccion { Abajo, Arriba, Izquierda, Derecha };
enum class TipoAtaque { Ninguno, Arco, Hacha };
enum class BandoJugador { Neutral, Empirista, Racionalista };

class Jugador : public QObject, public QGraphicsPixmapItem {
    Q_OBJECT
public:
    explicit Jugador(const QImage &mapaColisiones, QObject *padre = nullptr);
    void aparecerEn(int x, int y);
    void establecerTeclas(const QSet<int> &teclas);
    void establecerVelocidad(int pixelesPorTick);
    void establecerMsPorFrameAnim(int ms);
    void establecerDireccion(Direccion d);
    void establecerHitbox(int ancho, int alto);
    void cambiarMascara(const QImage &nuevaMascara);

    void habilitarArco(bool on) { modoArco = on; }
    void reproducirAtaqueArco();

    void habilitarHacha(bool on) { modoHacha = on; }
    void reproducirAtaqueHacha();
    QRectF areaGolpeHacha() const;

    BandoJugador bando() const { return bandoActual; }
    void setModoBatallaFinal(bool on);

    void cambiarBandoNeutral();
    void cambiarBandoEmpirista();
    void cambiarBandoRacionalista();

private slots:
    void actualizarMovimientoYAnimacion();

signals:
    void disparoArco(const QPointF &puntoSalida);
    void golpeHacha(const QRectF &areaGolpe);

private:
    void cargarAnimaciones();
    void cargarAnimAtaque();
    void cargarAnimAtaqueHacha();
    bool esSolido(int x, int y) const;
    QRect rectaDePiesEn(qreal x, qreal y) const;
    bool colisionaEn(qreal nx, qreal ny) const;
    void intentarMover(qreal dx, qreal dy);
    void recargarAnimacionesPorBando();

    BandoJugador bandoActual = BandoJugador::Neutral;

    QImage mascara;
    QSet<int> teclas;
    QMap<Direccion, QVector<QPixmap>> frames;
    Direccion direccionActual = Direccion::Abajo;
    Direccion direccionPendiente = Direccion::Abajo;
    int indiceFrame = 0;
    int acumuladorAnimMs = 0;
    int msPorFrame = 80;
    int velocidad = 2;
    int anchoSprite = 30, altoSprite = 47;
    int hitboxAncho = 16, hitboxAlto = 10;
    QTimer reloj;

    // Arco , Hacha
    bool modoArco = false;
    bool modoHacha = false;

    bool atacando = false;
    TipoAtaque tipoAtaqueActual = TipoAtaque::Ninguno;

    QVector<QPixmap> framesAtaque;
    QVector<QPixmap> framesAtaqueHacha;

    int indiceAtaque = 0;
    int acumuladorAtaque = 0;
    int msPorFrameAtaque = 70;

    bool disparoEmitidoEnEstaAnim = false;
    bool modoBatallaFinal = false;
};

#endif // JUGADOR_H
