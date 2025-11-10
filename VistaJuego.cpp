#include "VistaJuego.h"
#include <QGraphicsPixmapItem>
#include <QPixmap>
#include <QKeyEvent>
#include <QApplication>

VistaJuego::VistaJuego(QWidget *parent) : QGraphicsView(parent) {
    setWindowTitle("Proyecto Gamificación");
    setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);

    configurarEscena();

    fondoItem = escena.addPixmap(QPixmap());
    fondoItem->setZValue(0);

    cargarRecursos();
    crearJugador();
    posicionarJugadorInicio();
    crearHUD();
    crearPrompt();

    connect(&relojProximidad, &QTimer::timeout, this, &VistaJuego::actualizarProximidad);
    relojProximidad.start(40);

    connect(&relojRuleta, &QTimer::timeout, this, &VistaJuego::actualizarGiroRuleta);
    relojRuleta.setInterval(16);
}

void VistaJuego::configurarEscena() {
    setScene(&escena);
    setFocusPolicy(Qt::StrongFocus);
    setViewportUpdateMode(QGraphicsView::BoundingRectViewportUpdate);
    setCacheMode(QGraphicsView::CacheBackground);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setFrameShape(QFrame::NoFrame);
}

void VistaJuego::wheelEvent(QWheelEvent *e) {
    e->ignore();
}

void VistaJuego::cargarRecursos() {
    aplicarFondo(":/Images/LobbyPrincipal.png");
    aplicarMascara(":/Images/LobbyPrincipalCol.png");

    puertaNivel2 = QRect(230, 470, 8, 5);
    puertaCambioBandos = QRect(448, 361, 8, 5);
    puertaBatallaFinal = QRect(565, 255, 8, 5);
    puertaAulaKant = QRect(241, 117, 8, 5);
    puertaLabRene = QRect(221, 296, 8, 5);
    puertaNivel1 = QRect(62, 539, 8, 5);

    puertaSalidaFinal = QRect(733, 436, 60, 24);
}

void VistaJuego::crearJugador() {
    jugador = new Jugador(mascaraColisiones, this);
    jugador->establecerVelocidad(2);
    jugador->establecerMsPorFrameAnim(80);
    jugador->establecerHitbox(16, 10);
    escena.addItem(jugador);
    jugador->setZValue(10);
}

void VistaJuego::posicionarJugadorInicio() {
    if (nivelActual == "lobby") {
        jugador->aparecerEn(100, 640);
        jugador->establecerDireccion(Direccion::Arriba);
    } else if (nivelActual == "interior_nivel2") {
        jugador->aparecerEn(275, 655);
        jugador->establecerDireccion(Direccion::Arriba);
    }
}

void VistaJuego::crearHUD() {
    const int n = 4;
    const int sep = 10;
    int x = 12;
    int y = 12;
    QPixmap p(":/Images/CorazonVacio.png");
    for (int i = 0; i < n; ++i) {
        QLabel *l = new QLabel(this);
        l->setPixmap(p.scaled(24, 24, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        l->setGeometry(x + i * (24 + sep), y, 24, 24);
        l->setAttribute(Qt::WA_TranslucentBackground);
        l->show();
        corazones.append(l);
    }
    vidasActuales = 0;
}

void VistaJuego::crearPrompt() {
    txtInteraccion = new QGraphicsTextItem("Pulsa E para entrar");
    txtInteraccion->setDefaultTextColor(Qt::white);
    txtInteraccion->setZValue(50);
    txtInteraccion->setVisible(false);
    escena.addItem(txtInteraccion);
}

void VistaJuego::aplicarFondo(const QString &ruta) {
    QPixmap fondo(ruta);
    fondoItem->setPixmap(fondo);
    escena.setSceneRect(0, 0, fondo.width(), fondo.height());
    setFixedSize(fondo.width(), fondo.height());
}

void VistaJuego::aplicarMascara(const QString &ruta) {
    mascaraColisiones = QImage(ruta).convertToFormat(QImage::Format_RGBA8888);
    if (jugador) jugador->cambiarMascara(mascaraColisiones);
}

void VistaJuego::mostrarHUDCorazones(bool visible) {
    for (QLabel *c : corazones) {
        if (c) c->setVisible(visible);
    }
}

void VistaJuego::actualizarProximidad() {
    if (!jugador) return;

    if (nivelActual != "lobby" && nivelActual != "interior_nivel2") {
        txtInteraccion->setVisible(false);
        return;
    }
    txtInteraccion->setVisible(false);

    QRectF rj = jugador->sceneBoundingRect();

    if (nivelActual == "lobby") {
        bool mostrado = false;
        QRectF rjScene = jugador->sceneBoundingRect();

        QRect zonaN2 = puertaNivel2.adjusted(-10, -10, 10, 10);
        if (zonaN2.intersects(rjScene.toRect())) {
            QFont f; f.setBold(true);
            txtInteraccion->setFont(f);
            txtInteraccion->setPlainText("Pulsa E para entrar");
            qreal x = rjScene.center().x() - txtInteraccion->boundingRect().width() / 2.0;
            qreal y = rjScene.top() - 45;
            txtInteraccion->setPos(x, y);
            txtInteraccion->setVisible(true);
            mostrado = true;
        }

        if (!mostrado) {
            QRect zonaVideo = puertaNivel1.adjusted(-10, -10, 10, 10);
            if (zonaVideo.intersects(rjScene.toRect())) {
                QFont f; f.setBold(true);
                txtInteraccion->setFont(f);
                txtInteraccion->setPlainText("Pulsa E para entrar");
                qreal x = rjScene.center().x() - txtInteraccion->boundingRect().width() / 2.0;
                qreal y = rjScene.top() - 45;
                txtInteraccion->setPos(x, y);
                txtInteraccion->setVisible(true);
                mostrado = true;
            }
        }

        if (!mostrado) {
            QRect zonaBandos = puertaCambioBandos.adjusted(-10, -10, 10, 10);
            if (zonaBandos.intersects(rjScene.toRect())) {
                QFont f; f.setBold(true);
                txtInteraccion->setFont(f);
                txtInteraccion->setPlainText("Pulsa E para entrar");
                qreal x = rjScene.center().x() - txtInteraccion->boundingRect().width() / 2.0;
                qreal y = rjScene.top() - 45;
                txtInteraccion->setPos(x, y);
                txtInteraccion->setVisible(true);
            }
        }

        if (!mostrado) {
            QRect zonaBatalla = puertaBatallaFinal.adjusted(-10, -10, 10, 10);
            if (zonaBatalla.intersects(rjScene.toRect())) {
                QFont f; f.setBold(true);
                txtInteraccion->setFont(f);
                txtInteraccion->setPlainText("Pulsa E para entrar");
                qreal x = rjScene.center().x() - txtInteraccion->boundingRect().width() / 2.0;
                qreal y = rjScene.top() - 45;
                txtInteraccion->setPos(x, y);
                txtInteraccion->setVisible(true);
                mostrado = true;
            }
        }

        if (!aulaKantYaJugado &&  !mostrado) {
            QRect zonaAula = puertaAulaKant.adjusted(-10, -10, 10, 10);
            if (zonaAula.intersects(rjScene.toRect())) {
                QFont f; f.setBold(true);
                txtInteraccion->setFont(f);
                txtInteraccion->setPlainText("Pulsa E para entrar");
                qreal x = rjScene.center().x() - txtInteraccion->boundingRect().width() / 2.0;
                qreal y = rjScene.top() - 45;
                txtInteraccion->setPos(x, y);
                txtInteraccion->setVisible(true);
                mostrado = true;
            }
        }

        if (!labReneYaJugado && !mostrado) {
            QRect zonaLab = puertaLabRene.adjusted(-10, -10, 10, 10);
            if (zonaLab.intersects(rjScene.toRect())) {
                QFont f; f.setBold(true);
                txtInteraccion->setFont(f);
                txtInteraccion->setPlainText("Pulsa E para entrar");
                qreal x = rjScene.center().x() - txtInteraccion->boundingRect().width() / 2.0;
                qreal y = rjScene.top() - 45;
                txtInteraccion->setPos(x, y);
                txtInteraccion->setVisible(true);
                mostrado = true;
            }
        }

        if (todosLosJuegosCompletados && !mostrado) {
            QRect zonaFinal = puertaSalidaFinal.adjusted(-10, -10, 10, 10);
            if (zonaFinal.intersects(rjScene.toRect())) {
                QFont f; f.setBold(true);
                txtInteraccion->setFont(f);
                txtInteraccion->setPlainText("[E] - SALIR DEL JUEGO");
                qreal x = rjScene.center().x() - txtInteraccion->boundingRect().width() / 2.0;
                qreal y = rjScene.top() - 45;
                txtInteraccion->setPos(x, y);
                txtInteraccion->setVisible(true);
                mostrado = true;
            }
        }

        return;
    }

    if (nivelActual == "interior_nivel2") {
        bool mostrado = false;

        if (ruletaItem && !ruletaGirando) {
            QRectF rr = ruletaItem->sceneBoundingRect();
            QRectF zonaFrontal(rr.center().x() - 70, rr.bottom() + 6, 140, 40);
            if (zonaFrontal.intersects(rj)) {
                QFont f; f.setBold(true);
                txtInteraccion->setFont(f);
                txtInteraccion->setPlainText("Pulsa R para girar");
                qreal x = rr.center().x() - txtInteraccion->boundingRect().width() / 2.0;
                qreal y = rr.bottom() + 10;
                txtInteraccion->setPos(x, y);
                txtInteraccion->setVisible(true);
                mostrado = true;
            }
        }

        if (!mostrado && cienciaAbierta && !cienciaYaJugado) {
            if (puertaCiencia.adjusted(-10, -10, 10, 10).intersects(rj.toRect())) {
                QFont f; f.setBold(true);
                txtInteraccion->setFont(f);
                txtInteraccion->setPlainText("Pulsa E para entrar");
                qreal x = rj.center().x() - txtInteraccion->boundingRect().width() / 2.0;
                qreal y = rj.top() - 45;
                txtInteraccion->setPos(x, y);
                txtInteraccion->setVisible(true);
            }
        }

        if (!mostrado && politicaAbierta && !politicaYaJugado) {
            if (puertaPolitica.adjusted(-10, -10, 10, 10).intersects(rj.toRect())) {
                QFont f; f.setBold(true);
                txtInteraccion->setFont(f);
                txtInteraccion->setPlainText("Pulsa E para entrar");
                qreal x = rj.center().x() - txtInteraccion->boundingRect().width() / 2.0;
                qreal y = rj.top() - 45;
                txtInteraccion->setPos(x, y);
                txtInteraccion->setVisible(true);
                mostrado = true;
            }
        }

        if (!mostrado && arteAbierta && !arteYaJugado) {
            if (puertaArte.adjusted(-10, -10, 10, 10).intersects(rj.toRect())) {
                QFont f; f.setBold(true);
                txtInteraccion->setFont(f);
                txtInteraccion->setPlainText("Pulsa E para entrar");
                qreal x = rj.center().x() - txtInteraccion->boundingRect().width() / 2.0;
                qreal y = rj.top() - 45;
                txtInteraccion->setPos(x, y);
                txtInteraccion->setVisible(true);
                mostrado = true;
            }
        }

        if (!mostrado && historiaAbierta && !historiaYaJugado) {
            if (puertaHistoria.adjusted(-10, -10, 10, 10).intersects(rj.toRect())) {
                QFont f; f.setBold(true);
                txtInteraccion->setFont(f);
                txtInteraccion->setPlainText("Pulsa E para entrar");
                qreal x = rj.center().x() - txtInteraccion->boundingRect().width() / 2.0;
                qreal y = rj.top() - 45;
                txtInteraccion->setPos(x, y);
                txtInteraccion->setVisible(true);
                mostrado = true;
            }
        }

        bool todosCompletados = cienciaYaJugado && politicaYaJugado && arteYaJugado && historiaYaJugado;

        if (!mostrado && todosCompletados) {
            QRect zona = puertaSalidaInterior.adjusted(-10, -10, 10, 10);
            if (zona.intersects(rj.toRect())) {
                QFont f; f.setBold(true);
                txtInteraccion->setFont(f);
                txtInteraccion->setPlainText("[E] - SALIR");
                qreal x = rj.center().x() - txtInteraccion->boundingRect().width() / 2.0;
                qreal y = rj.top() + 5;
                txtInteraccion->setPos(x, y);
                txtInteraccion->setVisible(true);
                mostrado = true;
            }
        }
    }
}

void VistaJuego::setNivel(const QString &nombre) {
    nivelActual = nombre;

    if (nivelActual == "lobby") {
        aplicarFondo(":/Images/LobbyPrincipal.png");
        aplicarMascara(":/Images/LobbyPrincipalCol.png");
        puertaNivel2 = QRect(230, 470, 6, 4);

        mostrarRuleta(false);
        if (pinRuleta)  pinRuleta->setVisible(false);
        mostrarCandadosInterior(false);

        if (jugador) {
            jugador->aparecerEn(100, 640);
            jugador->establecerDireccion(Direccion::Arriba);
        }
    } else if (nivelActual == "interior_nivel2") {
        aplicarFondo(":/Images/InteriorCasaNivel2.png");
        aplicarMascara(":/Images/InteriorCasaNivel2Col.png");
        if (jugador) {
            jugador->aparecerEn(275, 655);
            jugador->establecerDireccion(Direccion::Arriba);
        }
        crearCandadosInterior();
        crearRuleta();
        crearPinRuleta();
        puertaCiencia = QRect(449, 120, 5, 5);
        puertaPolitica = QRect(204, 120, 5, 5);
        puertaArte = QRect( 82, 120, 5, 5);
        puertaHistoria = QRect(328, 120, 5, 5);

        puertaSalidaInterior = QRect(260, 660, 40, 10);
    }
}

void VistaJuego::abrirInteriorNivel2() {
    setNivel("interior_nivel2");
}

void VistaJuego::crearCandadosInterior() {
    QPixmap p(":/Images/CandadoCerrado.png");
    if (!candadoArte) {
        candadoArte = escena.addPixmap(p);
        candadoArte->setZValue(30);
    }
    if (!candadoPolitica) {
        candadoPolitica = escena.addPixmap(p);
        candadoPolitica->setZValue(30);
    }
    if (!candadoHistoria) {
        candadoHistoria = escena.addPixmap(p);
        candadoHistoria->setZValue(30);
    }
    if (!candadoCiencia) {
        candadoCiencia = escena.addPixmap(p);
        candadoCiencia->setZValue(30);
    }

    candadoArte->setPos(82, 75);
    candadoPolitica->setPos(204, 75);
    candadoHistoria->setPos(328, 75);
    candadoCiencia->setPos(449, 75);

    candadoArte->setVisible(!arteAbierta);
    candadoCiencia->setVisible(!cienciaAbierta);
    candadoPolitica->setVisible(!politicaAbierta);
    candadoHistoria->setVisible(!historiaAbierta);
}

void VistaJuego::mostrarCandadosInterior(bool visible) {
    if (candadoArte) candadoArte->setVisible(visible);
    if (candadoPolitica) candadoPolitica->setVisible(visible);
    if (candadoHistoria) candadoHistoria->setVisible(visible);
    if (candadoCiencia) candadoCiencia->setVisible(visible);
}

void VistaJuego::crearRuleta() {
    QPixmap p(":/Images/Ruleta.png");
    if (!ruletaItem) {
        ruletaItem = escena.addPixmap(p);
        ruletaItem->setZValue(25);
    } else {
        ruletaItem->setPixmap(p);
    }
    QSizeF s = escena.sceneRect().size();
    qreal x = (s.width() - p.width()) / 2.0;
    qreal y = (s.height() - p.height()) / 2.0 + 0;
    ruletaItem->setPos(x, y);
    ruletaItem->setTransformOriginPoint(p.width() / 2.0, p.height() / 2.0);
    ruletaItem->setRotation(anguloRuleta);
    ruletaItem->setVisible(true);

    areaRuleta = ruletaItem->mapToScene(ruletaItem->boundingRect()).boundingRect();
    ruletaRadio = p.width() * 0.5;
}

void VistaJuego::mostrarRuleta(bool visible) {
    if (ruletaItem) ruletaItem->setVisible(visible);
}

void VistaJuego::crearPinRuleta() {
    QPixmap p(":/Images/PinRuleta.png");
    if (!pinRuleta) {
        pinRuleta = escena.addPixmap(p);
        pinRuleta->setZValue(30);
    } else {
        pinRuleta->setPixmap(p);
    }

    QSizeF s = escena.sceneRect().size();

    qreal w = p.width();
    qreal h = p.height();

    qreal x = (s.width() / 2.0) + 70;
    qreal y = (s.height() / 2.0) - 90;

    pinRuleta->setPos(x, y);

    QPointF centro = ruletaItem->sceneBoundingRect().center();
    QPointF pinC   = pinRuleta->sceneBoundingRect().center();
    QPointF v = pinC - centro;
    anguloPinEscena = std::atan2(v.y(), v.x()) * 180.0 / M_PI;

    pinRuleta->setVisible(true);
}

void VistaJuego::iniciarGiroRuleta() {
    if (!ruletaItem) return;
    ruletaGirando = true;
    txtInteraccion->setVisible(false);
    anguloRuleta = std::fmod(anguloRuleta, 360.0);
    velocidadRuleta = 12.0 + QRandomGenerator::global()->generateDouble() * 6.0;
    relojRuleta.start();
}

void VistaJuego::actualizarGiroRuleta() {
    if (!ruletaItem) return;

    anguloRuleta += velocidadRuleta;
    if (anguloRuleta >= 360.0) anguloRuleta -= 360.0;
    ruletaItem->setRotation(anguloRuleta);

    velocidadRuleta *= 0.985;

    if (velocidadRuleta < 0.2) {
        velocidadRuleta = 0.0;
        relojRuleta.stop();

        Categoria cat = detectarCategoria();

        if (!categoriasDesbloqueadas.contains(int(cat))) {
            categoriasDesbloqueadas.insert(int(cat));
            tacharCategoria(cat);
            desbloquearCategoria(cat);
        }

        ruletaGirando = false;
    }
}

static inline qreal norm360(qreal a) {
    while (a < 0) a += 360.0;
    while (a >= 360.0) a -= 360.0;
    return a;
}

Categoria VistaJuego::detectarCategoria() const {
    if (!ruletaItem || !pinRuleta) return Categoria::Politica;

    const qreal cx = ruletaItem->pixmap().width()  * 0.5;
    const qreal cy = ruletaItem->pixmap().height() * 0.5;

    QPointF pinC_scene  = pinRuleta->sceneBoundingRect().center();
    QPointF pinC_local  = ruletaItem->mapFromScene(pinC_scene);

    QPointF v = pinC_local - QPointF(cx, cy);

    qreal rel = norm360(std::atan2(-v.y(), v.x()) * 180.0 / M_PI);

    if (rel >= 315 || rel < 45)   return Categoria::Politica;
    if (rel >= 45  && rel < 135)  return Categoria::Historia;
    if (rel >= 135 && rel < 225)  return Categoria::Arte;
    return Categoria::Ciencia;
}


void VistaJuego::tacharCategoria(Categoria cat) {
    if (!ruletaItem) return;

    const int i = int(cat);
    if (tachonCat[i]) return;

    const qreal cx = ruletaItem->pixmap().width()  * 0.5;
    const qreal cy = ruletaItem->pixmap().height() * 0.5;

    qreal base = 0.0;
    switch (cat) {
    case Categoria::Politica: base = 0; break;
    case Categoria::Historia: base = 90; break;
    case Categoria::Arte: base = 180; break;
    case Categoria::Ciencia:  base = 270; break;
    }

    const qreal r = ruletaItem->pixmap().width() * 0.45;
    const qreal rad = base * M_PI / 180.0;
    QPointF p0(cx, cy);
    QPointF p1(cx + std::cos(rad)*r, cy - std::sin(rad)*r);

    QPen pen(QColor(0,0,0,220), 6, Qt::SolidLine, Qt::RoundCap);
    tachonCat[i] = new QGraphicsLineItem(QLineF(p0, p1), ruletaItem);
    tachonCat[i]->setPen(pen);
    tachonCat[i]->setZValue(ruletaItem->zValue() + 3);
    tachonCat[i]->show();
}

void VistaJuego::desbloquearCategoria(Categoria cat) {
    QGraphicsPixmapItem *cerrado = nullptr;

    switch (cat) {
    case Categoria::Arte: cerrado = candadoArte;
        arteAbierta = true;
        break;
    case Categoria::Politica: cerrado = candadoPolitica;
        politicaAbierta = true;
        break;
    case Categoria::Historia: cerrado = candadoHistoria;
        historiaAbierta = true;
        break;
    case Categoria::Ciencia:  cerrado = candadoCiencia;
        cienciaAbierta = true;
        break;
    }
    if (!cerrado) return;

    QPixmap p(":/Images/CandadoAbierto.png");
    auto candadoAbierto = escena.addPixmap(p);
    candadoAbierto->setZValue(31);
    candadoAbierto->setPos(cerrado->pos());
    candadoAbierto->setVisible(true);

    cerrado->setVisible(false);

    QTimer::singleShot(2000, this, [this, candadoAbierto](){
        escena.removeItem(candadoAbierto);
        delete candadoAbierto;
    });
}

void VistaJuego::recalcularEstadoJuegos() {
    todosLosJuegosCompletados =
        aulaKantYaJugado  &&
        labReneYaJugado   &&
        cienciaYaJugado   &&
        politicaYaJugado  &&
        arteYaJugado      &&
        historiaYaJugado;
}

void VistaJuego::onCompletadaPerfecta() {
    if (vidasActuales >= corazones.size())
        return;

    QPixmap lleno(":/Images/CorazonLleno.png");
    corazones[vidasActuales]->setPixmap(
        lleno.scaled(24, 24, Qt::KeepAspectRatio, Qt::SmoothTransformation)
    );

    vidasActuales++;

    if (vidasActuales == corazones.size() && gestorLogros) {
        gestorLogros->marcarLogroCompletado("Completar los 4 corazones");
    }
}

void VistaJuego::keyPressEvent(QKeyEvent *e) {
    if (!e->isAutoRepeat()) {
        teclas.insert(e->key());
        if (jugador) jugador->establecerTeclas(teclas);
    }

    if (nivelActual == "cambio_bandos" || nivelActual == "aula_kant" || nivelActual == "lab_rene" || nivelActual == "nivel1") {
        QGraphicsView::keyPressEvent(e);
        return;
    }

    if (e->key() == Qt::Key_E) {
        if (nivelActual == "lobby") {
            QRectF rj = jugador->sceneBoundingRect();

            if (todosLosJuegosCompletados &&
                puertaSalidaFinal.adjusted(-10, -10, 10, 10).intersects(rj.toRect())) {

                emit salirAlMenuPrincipal();
                return;
            }

            if (puertaNivel2.intersects(rj.toRect())){
                abrirInteriorNivel2();
                return;
            }

            if (puertaNivel1.adjusted(-10, -10, 10, 10).intersects(rj.toRect())) {
                if (!nivelVideo) {
                    nivelVideo = new NivelVideo(this, jugador,
                                                ":/Images/InteriorCasaNivel1.png",
                                                ":/Images/InteriorCasaNivel1Col.png",
                                                this);
                    nivelVideo->cargar();

                    connect(nivelVideo, &NivelVideo::solicitarSalidaALobby, this, [this]() {
                        this->setScene(&escena);

                        if (jugador && !escena.items().contains(jugador))
                            escena.addItem(jugador);

                        aplicarFondo(":/Images/LobbyPrincipal.png");
                        aplicarMascara(":/Images/LobbyPrincipalCol.png");
                        nivelActual = "lobby";

                        if (jugador) {
                            jugador->aparecerEn(puertaNivel1.center().x(), puertaNivel1.bottom());
                            jugador->establecerDireccion(Direccion::Abajo);
                        }
                    });
                }
                mostrarHUDCorazones(false);

                nivelActual = "nivel1";
                nivelVideo->entrar(QPointF(270, 500));
                return;
            }

            if (puertaCambioBandos.adjusted(-10,-10,10,10).intersects(rj.toRect())) {
                if (!juegoCambioBandos) {
                    juegoCambioBandos =
                        new JuegoCambioBandos(this, jugador,
                                              ":/Images/InteriorCambioBandos.png",
                                              ":/Images/InteriorCambioBandosCol.png",
                                              this);
                    juegoCambioBandos->cargar();

                    connect(juegoCambioBandos, &JuegoCambioBandos::solicitarSalidaALobby,
                            this, [this]() {
                                this->setScene(&escena);

                                if (jugador && !escena.items().contains(jugador))
                                    escena.addItem(jugador);

                                aplicarFondo(":/Images/LobbyPrincipal.png");
                                aplicarMascara(":/Images/LobbyPrincipalCol.png");

                                nivelActual = "lobby";

                                if (jugador) {
                                    jugador->aparecerEn(420, 380);
                                    jugador->establecerDireccion(Direccion::Abajo);
                                }

                                mostrarHUDCorazones(true);
                            });
                }

                nivelActual = "cambio_bandos";
                mostrarHUDCorazones(false);

                juegoCambioBandos->entrar(QPointF(270, 500));
                return;
            }

            if (puertaBatallaFinal.adjusted(-10,-10,10,10).intersects(rj.toRect())) {
                if (!juegoBatallaFinal) {
                    juegoBatallaFinal =
                        new JuegoBatallaFinal(this, jugador,
                                              ":/Images/InteriorBatallaFinal.png",
                                              ":/Images/InteriorBatallaFinalCol.png",
                                              this);
                    juegoBatallaFinal->cargar();

                    connect(juegoBatallaFinal, &JuegoBatallaFinal::jugadorPerdioVida,
                            this, [this]() {
                                if (vidasActuales > 0) {
                                    QPixmap vacio(":/Images/CorazonVacio.png");
                                    vidasActuales--;
                                    corazones[vidasActuales]->setPixmap(
                                        vacio.scaled(24,24, Qt::KeepAspectRatio, Qt::SmoothTransformation));
                                }
                            });

                    connect(juegoBatallaFinal, &JuegoBatallaFinal::batallaTerminada, this, [this](bool gano) {
                                if (gano)
                                    gestorLogros->marcarLogroCompletado("Ganar la Batalla Final");

                                this->setScene(&escena);
                                if (jugador && !escena.items().contains(jugador))
                                    escena.addItem(jugador);
                                mostrarHUDCorazones(true);
                                aplicarFondo(":/Images/LobbyPrincipal.png");
                                aplicarMascara(":/Images/LobbyPrincipalCol.png");
                                nivelActual = "lobby";
                                if (jugador) {
                                    int x = puertaBatallaFinal.center().x();
                                    int y = puertaBatallaFinal.bottom();
                                    jugador->aparecerEn(x, y);
                                    jugador->establecerDireccion(Direccion::Abajo);
                                    jugador->setModoBatallaFinal(false);
                                }
                    });
                }
                mostrarHUDCorazones(false);

                juegoBatallaFinal->entrar(QPointF(350, 520), vidasActuales);
                return;
            }

            if (puertaAulaKant.adjusted(-10,-10,10,10).intersects(rj.toRect())) {
                if (aulaKantYaJugado)
                    return;

                if (!juegoAulaKant) {
                    juegoAulaKant = new JuegoAulaKant(this, jugador, ":/Images/JuegoAula.png", ":/Images/JuegoAulaCol1.png",this);
                    juegoAulaKant->cargar();

                    connect(juegoAulaKant, &JuegoAulaKant::solicitarSalidaALobby, this, [this]() {
                        this->setScene(&escena);

                        if (jugador && !escena.items().contains(jugador))
                            escena.addItem(jugador);

                        aplicarFondo(":/Images/LobbyPrincipal.png");
                        aplicarMascara(":/Images/LobbyPrincipalCol.png");
                        nivelActual = "lobby";

                        if (jugador) {
                            int x = puertaAulaKant.center().x() - 10;
                            int y = puertaAulaKant.bottom() + 2;
                            jugador->aparecerEn(x, y);
                            jugador->establecerDireccion(Direccion::Abajo);
                        }
                    });

                    connect(juegoAulaKant, &JuegoAulaKant::juegoCompletado, this, [this](bool perfecto){
                        aulaKantYaJugado = true;
                        if (perfecto) {
                            onCompletadaPerfecta();
                            gestorLogros->marcarLogroCompletado("Acertar todas las preguntas de Emmanuel Kant");
                        }
                        recalcularEstadoJuegos();
                    });
                }
                mostrarHUDCorazones(false);

                nivelActual = "aula_kant";
                juegoAulaKant->entrar(QPointF(365, 520));
                return;
            }

            if (puertaLabRene.adjusted(-10,-10,10,10).intersects(rj.toRect())) {
                if (labReneYaJugado)
                    return;

                if (!juegoLabRene) {
                    juegoLabRene = new JuegoLabRene(this, jugador, ":/Images/JuegoLabRene.png", ":/Images/JuegoLabReneCol.png", this);
                    juegoLabRene->cargar();

                    connect(juegoLabRene, &JuegoLabRene::solicitarSalidaALobby, this, [this]() {
                        this->setScene(&escena);

                        if (jugador && !escena.items().contains(jugador))
                            escena.addItem(jugador);

                        aplicarFondo(":/Images/LobbyPrincipal.png");
                        aplicarMascara(":/Images/LobbyPrincipalCol.png");
                        nivelActual = "lobby";

                        if (jugador) {
                            int x = puertaLabRene.center().x() - 20;
                            int y = puertaLabRene.bottom() + 2;
                            jugador->aparecerEn(x, y);
                            jugador->establecerDireccion(Direccion::Abajo);
                        }
                    });

                    connect(juegoLabRene, &JuegoLabRene::juegoCompletado, this, [this](bool perfecto){
                        labReneYaJugado = true;
                        if (perfecto) {
                            onCompletadaPerfecta();
                            gestorLogros->marcarLogroCompletado("Acertar todas las preguntas de Rene Descartes");
                        }
                        recalcularEstadoJuegos();
                    });
                }
                mostrarHUDCorazones(false);

                nivelActual = "lab_rene";
                juegoLabRene->entrar(QPointF(375, 520));
                return;
            }
            return;
        }

    } else if (nivelActual == "interior_nivel2") {
        QRectF rj = jugador->sceneBoundingRect();
        bool entro = false;

        if (cienciaAbierta && !cienciaYaJugado && puertaCiencia.adjusted(-10, -10, 10, 10).intersects(rj.toRect())) {
            if (!juegoCiencia) {
                juegoCiencia = new JuegoCiencia(this, jugador, ":/Images/JuegoCiencia.png", ":/Images/JuegoCienciaCol.png", this);
                juegoCiencia->cargar();
                connect(juegoCiencia, &JuegoCiencia::cienciaCompletadaPerfecta,
                        this, [this]() {
                            onCompletadaPerfecta();
                            gestorLogros->marcarLogroCompletado("Ganar el Juego de Ciencia");
                });

                connect(juegoCiencia, &JuegoCiencia::solicitarSalidaAPuertas, this, [this]() {
                    cienciaYaJugado = true;

                    this->setScene(&escena);

                    if (jugador && !escena.items().contains(jugador)) {
                        escena.addItem(jugador);
                    }

                    setNivel("interior_nivel2");

                    if (jugador) {
                        jugador->aparecerEn(449, 120);
                        jugador->establecerDireccion(Direccion::Abajo);
                    }
                    recalcularEstadoJuegos();
                });
            }
            juegoCiencia->entrar(QPointF(270, 500));
            entro = true;
        }

        if (!entro && politicaAbierta && !politicaYaJugado && puertaPolitica.adjusted(-10, -10, 10, 10).intersects(rj.toRect())) {
            if (!juegoPolitica) {
                juegoPolitica = new JuegoPolitica(this, jugador, ":/Images/JuegoPolitica.png", ":/Images/JuegoPoliticaCol.png", this);
                juegoPolitica->cargar();
                connect(juegoPolitica, &JuegoPolitica::politicaCompletadaPerfecta,
                        this, [this]() {
                            onCompletadaPerfecta();
                            gestorLogros->marcarLogroCompletado("Ganar el Juego de Política");
                });

                connect(juegoPolitica, &JuegoPolitica::solicitarSalidaAPuertas, this, [this]() {
                    politicaYaJugado = true;
                    this->setScene(&escena);

                    if (jugador && !escena.items().contains(jugador)) {
                        escena.addItem(jugador);
                    }
                    setNivel("interior_nivel2");

                    if (jugador) {
                        jugador->aparecerEn(204, 120);
                        jugador->establecerDireccion(Direccion::Abajo);
                        jugador->habilitarArco(false);
                    }
                    recalcularEstadoJuegos();
                });
            }
            juegoPolitica->entrar(QPointF(270, 500));
            entro = true;
        }

        if (!entro && arteAbierta && !arteYaJugado && puertaArte.adjusted(-10, -10, 10, 10).intersects(rj.toRect())) {
            if (!juegoArte) {
                juegoArte = new JuegoArte(this, jugador, ":/Images/JuegoArte.png", ":/Images/JuegoArteCol.png", this);
                juegoArte->cargar();

                connect(juegoArte, &JuegoArte::arteCompletadaPerfecta,
                        this, [this]() {
                            onCompletadaPerfecta();
                            gestorLogros->marcarLogroCompletado("Ganar el Juego de Arte");
                });

                connect(juegoArte, &JuegoArte::solicitarSalidaAPuertas, this, [this]() {
                    arteYaJugado = true;
                    this->setScene(&escena);

                    if (jugador && !escena.items().contains(jugador)) {
                        escena.addItem(jugador);
                    }
                    setNivel("interior_nivel2");

                    if (jugador) {
                        jugador->aparecerEn(82, 120);
                        jugador->establecerDireccion(Direccion::Abajo);
                    }
                    recalcularEstadoJuegos();
                });
            }
            juegoArte->entrar(QPointF(270, 500));
            entro = true;
        }

        if (!entro && historiaAbierta && !historiaYaJugado && puertaHistoria.adjusted(-10, -10, 10, 10).intersects(rj.toRect())) {
            if (!juegoHistoria) {
                juegoHistoria = new JuegoHistoria(this, jugador, ":/Images/JuegoHistoria.png", ":/Images/JuegoHistoriaCol.png", this);
                juegoHistoria->cargar();

                connect(juegoHistoria, &JuegoHistoria::historiaCompletadaPerfecta,
                        this, [this]() {
                            onCompletadaPerfecta();
                            gestorLogros->marcarLogroCompletado("Ganar el Juego de Historia");
                });

                connect(juegoHistoria, &JuegoHistoria::solicitarSalidaAPuertas, this, [this]() {
                    historiaYaJugado = true;
                    this->setScene(&escena);

                    if (jugador && !escena.items().contains(jugador)) {
                        escena.addItem(jugador);
                    }
                    setNivel("interior_nivel2");

                    if (jugador) {
                        jugador->aparecerEn(328, 120);
                        jugador->establecerDireccion(Direccion::Abajo);
                        jugador->habilitarHacha(false);
                    }
                    recalcularEstadoJuegos();
                });
            }
            juegoHistoria->entrar(QPointF(270, 500));
            entro = true;
        }

        bool todosCompletados = cienciaYaJugado && politicaYaJugado && arteYaJugado && historiaYaJugado;

        if (!entro && todosCompletados) {
            QRect zona = puertaSalidaInterior.adjusted(-10, -10, 10, 10);
            if (zona.intersects(rj.toRect())) {
                setNivel("lobby");

                if (jugador) {
                    int x = puertaNivel2.center().x();
                    int y = puertaNivel2.bottom() + 8;
                    jugador->aparecerEn(x, y);
                    jugador->establecerDireccion(Direccion::Arriba);
                }
                return;
            }
        }
    }

    if (e->key() == Qt::Key_R) {
        if (nivelActual == "interior_nivel2" && ruletaItem && !ruletaGirando) {
            QRectF rj = jugador->sceneBoundingRect();
            QRectF rr = ruletaItem->sceneBoundingRect();

            QRectF zonaFrontal(rr.center().x() - 70, rr.bottom() + 6, 140, 40);
            QRectF zonaRuleta  = rr.adjusted(-12, -12, 12, 12);

            if (zonaFrontal.intersects(rj) || zonaRuleta.intersects(rj))
                iniciarGiroRuleta();
        }
    }

    if (e->key() == Qt::Key_F) {
        if (nivelActual == "lobby" || nivelActual == "interior_nivel2") {
            VentanaLogros v(gestorLogros, this);
            v.exec();
        }
    }

    QGraphicsView::keyPressEvent(e);
}

void VistaJuego::keyReleaseEvent(QKeyEvent *e) {
    if (!e->isAutoRepeat()) { teclas.remove(e->key()); if (jugador) jugador->establecerTeclas(teclas); }
    QGraphicsView::keyReleaseEvent(e);
}

