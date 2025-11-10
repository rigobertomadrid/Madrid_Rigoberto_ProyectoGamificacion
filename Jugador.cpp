#include "Jugador.h"
#include <QKeyEvent>
#include <QtMath>

Jugador::Jugador(const QImage &mapaColisiones, QObject *padre)
    : QObject(padre), QGraphicsPixmapItem(), mascara(mapaColisiones.convertToFormat(QImage::Format_RGBA8888)) {
    setZValue(10);
    cargarAnimaciones();
    cargarAnimAtaque();
    cargarAnimAtaqueHacha();
    establecerDireccion(Direccion::Abajo);
    setPixmap(frames[direccionActual][0]);
    anchoSprite = pixmap().width();
    altoSprite = pixmap().height();
    connect(&reloj, &QTimer::timeout, this, &Jugador::actualizarMovimientoYAnimacion);
    reloj.start(16);
}

void Jugador::aparecerEn(int x, int y) { setPos(x, y); }
void Jugador::establecerTeclas(const QSet<int> &t) { teclas = t; }
void Jugador::establecerVelocidad(int v) { velocidad = v; }
void Jugador::establecerMsPorFrameAnim(int ms) { msPorFrame = ms; }
void Jugador::establecerHitbox(int ancho, int alto) { hitboxAncho = ancho; hitboxAlto = alto; }

void Jugador::cambiarMascara(const QImage &nuevaMascara) {
    mascara = nuevaMascara.convertToFormat(QImage::Format_RGBA8888);
}

void Jugador::establecerDireccion(Direccion d) {
    if (atacando) return;

    if (direccionActual != d) {
        direccionActual = d;
        indiceFrame = 0;
        acumuladorAnimMs = 0;
        setPixmap(frames[direccionActual][indiceFrame]);
    }
}

void Jugador::reproducirAtaqueArco() {
    if (!modoArco) return;
    if (framesAtaque.isEmpty()) return;

    atacando = true;
    tipoAtaqueActual = TipoAtaque::Arco;
    indiceAtaque = 0;
    acumuladorAtaque = 0;
    disparoEmitidoEnEstaAnim = false;

    direccionActual = Direccion::Abajo;
    setPixmap(framesAtaque[indiceAtaque]);
}

void Jugador::reproducirAtaqueHacha() {
    if (!modoHacha) return;
    if (framesAtaqueHacha.isEmpty()) return;

    atacando = true;
    tipoAtaqueActual = TipoAtaque::Hacha;
    indiceAtaque = 0;
    acumuladorAtaque = 0;
    disparoEmitidoEnEstaAnim = false;

    direccionActual = Direccion::Abajo;
    setPixmap(framesAtaqueHacha[indiceAtaque]);
}

void Jugador::actualizarMovimientoYAnimacion() {
    if (atacando) {
        acumuladorAtaque += 16;
        if (acumuladorAtaque >= msPorFrameAtaque) {
            acumuladorAtaque = 0;
            indiceAtaque++;

            if (tipoAtaqueActual == TipoAtaque::Arco) {
                int frameDisparo = 3;
                if (!disparoEmitidoEnEstaAnim &&
                    indiceAtaque >= frameDisparo &&
                    indiceAtaque < framesAtaque.size())
                {
                    QPointF pSalida = pos();
                    pSalida.rx() += anchoSprite / 2.0 - 22;
                    pSalida.ry() += altoSprite / 2.0 - 20;
                    emit disparoArco(pSalida);
                    disparoEmitidoEnEstaAnim = true;
                }

                if (indiceAtaque >= framesAtaque.size()) {
                    atacando = false;
                    tipoAtaqueActual = TipoAtaque::Ninguno;
                    indiceAtaque = 0;
                    disparoEmitidoEnEstaAnim = false;
                    setPixmap(frames[direccionActual][0]);
                } else {
                    setPixmap(framesAtaque[indiceAtaque]);
                }
            }
            else if (tipoAtaqueActual == TipoAtaque::Hacha) {
                int frameGolpe = 3;
                if (!disparoEmitidoEnEstaAnim &&
                    indiceAtaque >= frameGolpe &&
                    indiceAtaque < framesAtaqueHacha.size())
                {
                    emit golpeHacha(areaGolpeHacha());
                    disparoEmitidoEnEstaAnim = true;
                }

                if (indiceAtaque >= framesAtaqueHacha.size()) {
                    atacando = false;
                    tipoAtaqueActual = TipoAtaque::Ninguno;
                    indiceAtaque = 0;
                    disparoEmitidoEnEstaAnim = false;
                    setPixmap(frames[direccionActual][0]);
                } else {
                    setPixmap(framesAtaqueHacha[indiceAtaque]);
                }
            }
            else {
                atacando = false;
                tipoAtaqueActual = TipoAtaque::Ninguno;
                indiceAtaque = 0;
                disparoEmitidoEnEstaAnim = false;
                setPixmap(frames[direccionActual][0]);
            }
        }
        return;
    }

    QPointF v(0,0);
    if (teclas.contains(Qt::Key_W) || teclas.contains(Qt::Key_Up)) {
        v.ry() -= velocidad;
        direccionPendiente = Direccion::Arriba;
    }
    if (teclas.contains(Qt::Key_S) || teclas.contains(Qt::Key_Down)) {
        v.ry() += velocidad;
        direccionPendiente = Direccion::Abajo;
    }
    if (teclas.contains(Qt::Key_A) || teclas.contains(Qt::Key_Left)) {
        v.rx() -= velocidad;
        direccionPendiente = Direccion::Izquierda;
    }
    if (teclas.contains(Qt::Key_D) || teclas.contains(Qt::Key_Right)) {
        v.rx() += velocidad;
        direccionPendiente = Direccion::Derecha;
    }

    bool moviendo = (v.x() != 0 || v.y() != 0);
    if (moviendo) {
        establecerDireccion(direccionPendiente);
        intentarMover(v.x(), 0);
        intentarMover(0, v.y());
        acumuladorAnimMs += 16;
        if (acumuladorAnimMs >= msPorFrame) {
            acumuladorAnimMs = 0;
            indiceFrame = (indiceFrame + 1) % frames[direccionActual].size();
            setPixmap(frames[direccionActual][indiceFrame]);
        }
    } else {
        indiceFrame = 0;
        setPixmap(frames[direccionActual][indiceFrame]);
    }
}


void Jugador::cargarAnimaciones() {
    frames.clear();

    auto cargar9 = [&](const QString &base) {
        QVector<QPixmap> v;
        v.push_back(QPixmap(base + ".png"));
        for (int i = 1; i <= 8; ++i)
            v.push_back(QPixmap(base + QString::number(i) + ".png"));
        return v;
    };

    switch (bandoActual) {
    case BandoJugador::Neutral:
        // Neutral nunca usa arma
        frames[Direccion::Abajo]     = cargar9(":/Images/PersonajeWalk/walk_up");
        frames[Direccion::Arriba]    = cargar9(":/Images/PersonajeWalk/walk_down");
        frames[Direccion::Izquierda] = cargar9(":/Images/PersonajeWalk/walk_left");
        frames[Direccion::Derecha]   = cargar9(":/Images/PersonajeWalk/walk_right");
        break;

    case BandoJugador::Empirista: {
        QString base;
        if (modoBatallaFinal)
            base = ":/Images/WalkArmaPersonajeEmpirista/walkArmaPersonajeEmpirista";
        else
            base = ":/Images/WalkPersonajeEmpirista/walkEmpirista";

        frames[Direccion::Abajo]     = cargar9(base + "_up");
        frames[Direccion::Arriba]    = cargar9(base + "_down");
        frames[Direccion::Izquierda] = cargar9(base + "_left");
        frames[Direccion::Derecha]   = cargar9(base + "_right");
        break;
    }

    case BandoJugador::Racionalista: {
        QString base;
        if (modoBatallaFinal)
            base = ":/Images/WalkArmaPersonajeRacionalista/walkArmaPersonajeRacionalista";
        else
            base = ":/Images/WalkPersonajeRacionalista/walkRacionalista";

        frames[Direccion::Abajo]     = cargar9(base + "_up");
        frames[Direccion::Arriba]    = cargar9(base + "_down");
        frames[Direccion::Izquierda] = cargar9(base + "_left");
        frames[Direccion::Derecha]   = cargar9(base + "_right");
        break;
    }
    }
}


void Jugador::cargarAnimAtaque() {
    framesAtaque.clear();
    QString base = ":/Images/PersonajeArmaArco/attackarco_down";
    QPixmap p0(base + ".png");
    if (!p0.isNull()) framesAtaque.push_back(p0);
    for (int i = 1; i <= 12; ++i) {
        QPixmap px(base + QString::number(i) + ".png");
        if (!px.isNull())
            framesAtaque.push_back(px);
    }
}

void Jugador::cargarAnimAtaqueHacha() {
    framesAtaqueHacha.clear();

    QString base;

    if (modoBatallaFinal) {
        if (bandoActual == BandoJugador::Empirista) {
            base = ":/Images/AttackPersonajeEmpirista/attackPersonajeEmpirista_right";
        } else if (bandoActual == BandoJugador::Racionalista) {
            base = ":/Images/AttackPersonajeRacionalista/attackPersonajeRacionalista_left";
        } else {
            base = ":/Images/PersonajeArmaHacha/attackHacha_down";
        }
    } else {
        base = ":/Images/PersonajeArmaHacha/attackHacha_down";
    }

    QPixmap p0(base + ".png");
    if (!p0.isNull())
        framesAtaqueHacha.push_back(p0);

    for (int i = 1; i <= 5; ++i) {
        QPixmap px(base + QString::number(i) + ".png");
        if (!px.isNull())
            framesAtaqueHacha.push_back(px);
    }
}

bool Jugador::esSolido(int x, int y) const {
    if (x < 0 || y < 0 || x >= mascara.width() || y >= mascara.height()) return true;
    QColor c = mascara.pixelColor(x, y);
    return (c.alpha() > 200 && c.red() < 20 && c.green() < 20 && c.blue() < 20);
}

QRect Jugador::rectaDePiesEn(qreal x, qreal y) const {
    int hbX = int(x) + (anchoSprite - hitboxAncho) / 2;
    int hbY = int(y) + (altoSprite - hitboxAlto);
    return QRect(hbX, hbY, hitboxAncho, hitboxAlto);
}

bool Jugador::colisionaEn(qreal nx, qreal ny) const {
    QRect r = rectaDePiesEn(nx, ny);
    for (int px = r.left(); px <= r.right(); px += qMax(1, r.width() / 3)) {
        if (esSolido(px, r.top())) return true;
        if (esSolido(px, r.bottom())) return true;
    }
    for (int py = r.top(); py <= r.bottom(); py += qMax(1, r.height() / 2)) {
        if (esSolido(r.left(), py)) return true;
        if (esSolido(r.right(), py)) return true;
    }
    return false;
}

void Jugador::intentarMover(qreal dx, qreal dy) {
    if (dx == 0 && dy == 0) return;
    qreal nx = x() + dx;
    qreal ny = y() + dy;
    if (!colisionaEn(nx, ny)) setPos(nx, ny);
}

QRectF Jugador::areaGolpeHacha() const {
    QRectF r = rectaDePiesEn(x(), y());

    const int extraAlcance = 50;
    const int extraAncho = 15;

    if (direccionActual == Direccion::Abajo) {
        r.adjust(-extraAncho, 0, extraAncho, extraAlcance);
    }
    else if (direccionActual == Direccion::Arriba) {
        r.adjust(-extraAncho, -extraAlcance, extraAncho, 0);
    }
    else if (direccionActual == Direccion::Izquierda) {
        r.adjust(-extraAlcance, -extraAncho, 0, extraAncho);
    }
    else {
        r.adjust(0, -extraAncho, extraAlcance, extraAncho);
    }

    return r;
}

void Jugador::recargarAnimacionesPorBando() {
    cargarAnimaciones();
    cargarAnimAtaque();
    cargarAnimAtaqueHacha();

    indiceFrame = 0;
    acumuladorAnimMs = 0;

    if (!frames[direccionActual].isEmpty())
        setPixmap(frames[direccionActual][indiceFrame]);

    anchoSprite = pixmap().width();
    altoSprite  = pixmap().height();
}

void Jugador::cambiarBandoNeutral() {
    bandoActual = BandoJugador::Neutral;
    recargarAnimacionesPorBando();
}

void Jugador::cambiarBandoEmpirista() {
    bandoActual = BandoJugador::Empirista;
    recargarAnimacionesPorBando();
}

void Jugador::cambiarBandoRacionalista() {
    bandoActual = BandoJugador::Racionalista;
    recargarAnimacionesPorBando();
}

void Jugador::setModoBatallaFinal(bool on)
{
    modoBatallaFinal = on;
    recargarAnimacionesPorBando();
}


