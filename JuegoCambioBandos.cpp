#include "JuegoCambioBandos.h"
#include "Jugador.h"

#include <QFontDatabase>
#include <QKeyEvent>

JuegoCambioBandos::JuegoCambioBandos(QGraphicsView *vista, Jugador *jugador, const QString &rutaFondo, const QString &rutaColision, QObject *parent)
    : QGraphicsScene(parent), v(vista), j(jugador), rf(rutaFondo),rc(rutaColision) {
    connect(&relojProximidad, &QTimer::timeout,
            this, &JuegoCambioBandos::actualizarProximidad);
    relojProximidad.setInterval(40);
}

void JuegoCambioBandos::cargar() {
    cargarFuente();

    QPixmap p(rf);
    fondo = addPixmap(p);
    fondo->setZValue(0);

    setSceneRect(0, 0, 560, 560);
    colision = QImage(rc).convertToFormat(QImage::Format_RGBA8888);

    if (v) {
        v->setScene(this);
        v->setSceneRect(0, 0, 560, 560);
        v->setFixedSize(560, 560);
        v->setAlignment(Qt::AlignLeft | Qt::AlignTop);
        v->setTransform(QTransform());
        v->setFocusPolicy(Qt::StrongFocus);
    }

    zonaEmpiristas = QRectF( 62, 182, 164, 164);
    zonaRacionalistas = QRectF(337, 182, 164, 164);

    zonaSalida = QRectF(270, 505, 120, 70);

    QFont f = fuentePixel;
    f.setPointSize(6);
    txtElegir = addText("", f);
    txtElegir->setDefaultTextColor(Qt::white);
    txtElegir->setZValue(50);
    txtElegir->setVisible(false);

    txtSalir = addText("", f);
    txtSalir->setDefaultTextColor(Qt::white);
    txtSalir->setZValue(50);
    txtSalir->setVisible(false);

    bandoElegido = false;
    relojProximidad.start();
    setFocus();
}

void JuegoCambioBandos::entrar(const QPointF &posEntrada) {
    if (v) v->setScene(this);

    if (j && !items().contains(j)) {
        addItem(j);
    }
    if (j) {
        j->cambiarMascara(colision);
        j->aparecerEn(int(posEntrada.x()), int(posEntrada.y()));
        j->establecerDireccion(Direccion::Arriba);
    }
}

void JuegoCambioBandos::cargarFuente() {
    int id = QFontDatabase::addApplicationFont(":/Fonts/PressStart2P-Regular.ttf");
    if (id != -1) {
        QString family = QFontDatabase::applicationFontFamilies(id).value(0);
        fuentePixel = QFont(family, 6);
    } else {
        fuentePixel = QFont("Courier New", 6);
    }
}

void JuegoCambioBandos::actualizarProximidad() {
    if (!j) return;

    QRectF rj = j->sceneBoundingRect();
    QPointF centro = rj.center();

    txtElegir->setVisible(false);
    txtSalir->setVisible(false);

    if (!bandoElegido) {
        if (zonaEmpiristas.contains(centro) || zonaRacionalistas.contains(centro)) {
            QRectF zona = zonaEmpiristas.contains(centro) ? zonaEmpiristas : zonaRacionalistas;

            txtElegir->setPlainText("[R] - ELEGIR BANDO");
            QRectF br = txtElegir->boundingRect();
            qreal x = zona.center().x() - br.width() / 2.0;
            qreal y = zona.top() - 10;
            txtElegir->setPos(x, y);
            txtElegir->setVisible(true);
        }
    } else {
        if (zonaSalida.contains(centro)) {
            txtSalir->setPlainText("[E] - SALIR");
            QRectF br = txtSalir->boundingRect();
            qreal x = centro.x() - br.width() / 2.0;
            qreal y = rj.bottom() + 5;
            txtSalir->setPos(x, y);
            txtSalir->setVisible(true);
        }
    }
}

void JuegoCambioBandos::keyPressEvent(QKeyEvent *event) {
    if (!j) {
        QGraphicsScene::keyPressEvent(event);
        return;
    }

    if (event->key() == Qt::Key_R && !bandoElegido) {
        QRectF rj = j->sceneBoundingRect();
        QPointF centro = rj.center();

        if (zonaEmpiristas.contains(centro)) {
            j->cambiarBandoEmpirista();
            bandoElegido = true;
        } else if (zonaRacionalistas.contains(centro)) {
            j->cambiarBandoRacionalista();
            bandoElegido = true;
        }

        if (bandoElegido && txtElegir) {
            txtElegir->setVisible(false);
            if (v) {
                VistaJuego *vistaJuego = qobject_cast<VistaJuego*>(v);
                if (vistaJuego && vistaJuego->getGestorLogros())
                    vistaJuego->getGestorLogros()->marcarLogroCompletado("Elegir un Bando");
            }
        }
        return;
    }

    if (event->key() == Qt::Key_E && bandoElegido) {
        QRectF rj = j->sceneBoundingRect();
        qDebug() << "Centro jugador:" << rj.center() << "zonaSalida:" << zonaSalida;
        if (zonaSalida.contains(rj.center())) {
            bandoElegido = false;
            QTimer::singleShot(50, this, [this]() {
                emit solicitarSalidaALobby();
            });
            return;
        }
    }

    QGraphicsScene::keyPressEvent(event);
}
