#include "NivelVideo.h"
#include "Jugador.h"
#include <QFontDatabase>
#include <QKeyEvent>
#include <QDebug>

NivelVideo::NivelVideo(QGraphicsView *vista, Jugador *jugador, const QString &rutaFondo, const QString &rutaColision, QObject *parent)
    : QGraphicsScene(parent), v(vista), j(jugador), rf(rutaFondo), rc(rutaColision) {
    connect(&relojProximidad, &QTimer::timeout,
            this, &NivelVideo::actualizarProximidad);
    relojProximidad.setInterval(40);
}

void NivelVideo::cargar() {
    cargarFuente();

    QPixmap p(rf);
    fondo = addPixmap(p);
    fondo->setZValue(0);

    setSceneRect(0, 0, p.width(), p.height());
    colision = QImage(rc).convertToFormat(QImage::Format_RGBA8888);

    if (v) {
        v->setScene(this);
        v->setSceneRect(0, 0, p.width(), p.height());
        v->setFixedSize(p.width(), p.height());
        v->setAlignment(Qt::AlignLeft | Qt::AlignTop);
        v->setTransform(QTransform());
        v->setFocusPolicy(Qt::StrongFocus);
    }

    zonaTelevisor = QRectF(210, 90, 168, 180);
    zonaSalida = QRectF(260, 520, 60, 30);

    QFont f = fuentePixel;
    f.setPointSize(6);

    txtInteraccion = addText("", f);
    txtInteraccion->setDefaultTextColor(Qt::white);
    txtInteraccion->setZValue(50);
    txtInteraccion->setVisible(false);

    relojProximidad.start();
    setFocus();
}

void NivelVideo::entrar(const QPointF &posEntrada) {
    if (v) v->setScene(this);

    if (j && !items().contains(j))
        addItem(j);

    if (j) {
        j->cambiarMascara(colision);
        j->aparecerEn(int(posEntrada.x()), int(posEntrada.y()));
        j->establecerDireccion(Direccion::Arriba);
    }
}

void NivelVideo::cargarFuente() {
    int id = QFontDatabase::addApplicationFont(":/Fonts/PressStart2P-Regular.ttf");
    if (id != -1) {
        QString family = QFontDatabase::applicationFontFamilies(id).value(0);
        fuentePixel = QFont(family, 6);
    } else {
        fuentePixel = QFont("Courier New", 6);
    }
}

void NivelVideo::actualizarProximidad() {
    if (!j) return;

    QRectF rj = j->sceneBoundingRect();
    QPointF centro = rj.center();

    txtInteraccion->setVisible(false);

    if (zonaTelevisor.adjusted(-10, -10, 10, 10).contains(centro)) {
        txtInteraccion->setPlainText("[R] - REPRODUCIR VIDEO");
        QRectF br = txtInteraccion->boundingRect();
        qreal x = zonaTelevisor.center().x() - br.width() / 2.0 - 15;
        qreal y = zonaTelevisor.top() - 10;
        txtInteraccion->setPos(x, y);
        txtInteraccion->setVisible(true);
        return;
    }

    if (zonaSalida.adjusted(-10, -10, 10, 10).contains(centro)) {
        txtInteraccion->setPlainText("[E] - SALIR");
        QRectF br = txtInteraccion->boundingRect();
        qreal x = centro.x() - br.width() / 2.0;
        qreal y = rj.bottom() + 5;
        txtInteraccion->setPos(x, y);
        txtInteraccion->setVisible(true);
        return;
    }
}

void NivelVideo::keyPressEvent(QKeyEvent *event) {
    if (!j) {
        QGraphicsScene::keyPressEvent(event);
        return;
    }

    QRectF rj = j->sceneBoundingRect();
    QPointF centro = rj.center();

    if (event->key() == Qt::Key_E) {
        if (zonaSalida.contains(centro)) {
            emit solicitarSalidaALobby();
            return;
        }
    }

    if (event->key() == Qt::Key_R) {
        if (zonaTelevisor.contains(centro)) {
            qDebug() << "Reproducir video (pendiente).";
            return;
        }
    }

    QGraphicsScene::keyPressEvent(event);
}


