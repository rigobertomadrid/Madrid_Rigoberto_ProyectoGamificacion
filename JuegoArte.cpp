#include "JuegoArte.h"
#include "Jugador.h"
#include <QFontDatabase>
#include <QPixmap>
#include <QKeyEvent>
#include <QPainterPath>

JuegoArte::JuegoArte(QGraphicsView *vista, Jugador *jugador, const QString &rutaFondo, const QString &rutaColision, QObject *parent)
    : QGraphicsScene(parent), v(vista), j(jugador), rf(rutaFondo), rc(rutaColision) {
    connect(&timerSeca, &QTimer::timeout, this, &JuegoArte::onTimerSecar);
    timerSeca.setSingleShot(true);
}

void JuegoArte::cargar() {
    cargarFuente();

    QPixmap p(rf);
    fondo = addPixmap(p);
    fondo->setZValue(0);

    setSceneRect(0, 0, 560, 560);
    colision = QImage(rc).convertToFormat(QImage::Format_RGBA8888);

    if (v) {
        v->setSceneRect(0, 0, 560, 560);
        v->setFixedSize(560, 560);
        v->setAlignment(Qt::AlignLeft | Qt::AlignTop);
        v->setTransform(QTransform());
        v->setFocusPolicy(Qt::StrongFocus);
    }

    crearPanelPreguntasArte();
    cargarPreguntas();
    mostrarPreguntaActual();
    crearCultivos();

    crearEtiquetasLetras();
    crearPromptResponder();
    connect(&relojResponder, &QTimer::timeout,
            this, &JuegoArte::actualizarPromptResponder);
    relojResponder.start(40);

    preguntasRespondidas = 0;
    aciertos = 0;
    puedeResponder = true;

    if (!txtSalir) {
        txtSalir = addText("[E] - SALIR", fuentePixel);
        txtSalir->setDefaultTextColor(Qt::white);
        txtSalir->setZValue(120);
        txtSalir->setVisible(false);
    }

    connect(&relojProximidad, &QTimer::timeout,
            this, &JuegoArte::actualizarProximidad);
    relojProximidad.start(40);

    setFocus();
}

void JuegoArte::entrar(const QPointF &pos) {
    if (v) v->setScene(this);

    if (j && !items().contains(j)) {
        addItem(j);
    }
    if (j) {
        j->cambiarMascara(colision);
        j->aparecerEn(int(pos.x()), int(pos.y()));

        zonaSalida = QRectF(pos.x() - 30, pos.y() - 20, 60, 40);
    }
}

void JuegoArte::cargarFuente() {
    int id = QFontDatabase::addApplicationFont(":/Fonts/PressStart2P-Regular.ttf");
    if (id != -1) {
        QString family = QFontDatabase::applicationFontFamilies(id).value(0);
        fuentePixel = QFont(family, 6);
    } else {
        fuentePixel = QFont("Courier New", 6);
    }
}

void JuegoArte::crearPanelPreguntasArte() {
    const qreal x = 35.0;
    const qreal y = 39.0;
    const qreal w = 492.0;
    const qreal h = 96.0;
    panelRect = QRectF(x, y, w, h);

    QPainterPath path;
    path.addRoundedRect(panelRect, 10, 10);

    panelPreg = addPath(path,
                        QPen(QColor(0,0,0), 4),
                        QBrush(QColor(0,0,0,185)));
    panelPreg->setZValue(50);

    txtPregunta = addText("", fuentePixel);
    txtPregunta->setDefaultTextColor(Qt::white);
    txtPregunta->setPos(x + 8, y + 4);
    txtPregunta->setTextWidth(w - 16);
    txtPregunta->setZValue(60);

    txtOpciones = addText("", fuentePixel);
    txtOpciones->setDefaultTextColor(Qt::white);
    txtOpciones->setPos(x + 8, y + 30);
    txtOpciones->setTextWidth(w - 16);
    txtOpciones->setZValue(60);
}

void JuegoArte::cargarPreguntas() {
    // 1
    PreguntaArte p1;
    p1.enunciado = "1. Uno de los siguientes personajes fue el encargado de pintar la capilla Sixtina:";
    p1.opA = "A) Miguel Angel.";
    p1.opB = "B) Donatello.";
    p1.opC = "C) Leonardo Da Vinci.";
    p1.opD = "D) Francis Bacon.";
    p1.letraCorrecta = "A";
    cola.encolar(p1);

    // 2
    PreguntaArte p2;
    p2.enunciado = "2. Genio del renacimiento que esculpio el Moises, el David y la Pietá:";
    p2.opA = "A) Miguel Angel Buonarroti.";
    p2.opB = "B) Leonardo Da Vinci.";
    p2.opC = "C) Rafael Sanzio.";
    p2.opD = "D) Galileo Galilei.";
    p2.letraCorrecta = "A";
    cola.encolar(p2);

    // 3
    PreguntaArte p3;
    p3.enunciado = "3. Durante el renacimiento el estilo artistico que impregno el arte, la filosofia y la escritura fue:";
    p3.opA = "A) El Gotico.";
    p3.opB = "B) El barroco.";
    p3.opC = "C) El clasicismo.";
    p3.opD = "D) El Romanticismo.";
    p3.letraCorrecta = "B";
    cola.encolar(p3);

    // 4
    PreguntaArte p4;
    p4.enunciado = "4. Durante el renacimiento surge una nueva vision reflejada en arte, politica y ciencias sociales, llamada:";
    p4.opA = "A) Antropocentrismo.";
    p4.opB = "B) Humanismo.";
    p4.opC = "C) Paradigma antropologico.";
    p4.opD = "D) Teocentrismo.";
    p4.letraCorrecta = "B";
    cola.encolar(p4);

    // 5
    PreguntaArte p5;
    p5.enunciado = "5. Cuatro genios del renacimiento (Leonardo, Donatello, Rafael y Michelangelo) aparecen en los comics de:";
    p5.opA = "A) Las tortugas ninjas.";
    p5.opB = "B) Los caballeros del Zodiaco.";
    p5.opC = "C) Los cuatro fantasticos.";
    p5.opD = "D) Los antagonistas de Attack Titan.";
    p5.letraCorrecta = "A";
    cola.encolar(p5);
}

void JuegoArte::mostrarPreguntaActual() {
    if (!cola.hayPregunta()) return;
    PreguntaArte p = cola.actual();

    if (txtPregunta) {
        QString htmlPregunta = "<div style='line-height:155%;'>" + p.enunciado + "</div>";
        txtPregunta->setHtml(htmlPregunta);
    }

    if (txtOpciones) {
        QString html;
        html  = p.opA + "<br><br>";
        html += p.opB + "<br><br>";
        html += p.opC + "<br><br>";
        html += p.opD;
        txtOpciones->setHtml(html);
    }
}

void JuegoArte::crearCultivos() {
    QPointF posiciones[4] = {
        QPointF(48, 182),
        QPointF(48, 332),
        QPointF(290, 182),
        QPointF(292, 320)
    };

    for (int i = 0; i < 4; ++i) {
        QPixmap p(rutasPlanta[i]);
        cultivos[i] = addPixmap(p);
        cultivos[i]->setZValue(5);
        cultivos[i]->setPos(posiciones[i]);
        cultivos[i]->setVisible(false);
    }
}

void JuegoArte::limpiarCultivos() {
    for (int i = 0; i < 4; ++i) {
        if (cultivos[i]) {
            cultivos[i]->setVisible(false);
        }
    }
}

void JuegoArte::crearEtiquetasLetras() {
    QFont f = fuentePixel;
    f.setPointSize(6);

    lblA = addText("A)", f);
    lblA->setDefaultTextColor(Qt::white);
    lblA->setZValue(40);
    lblA->setPos(48, 301);
    lblA->setVisible(false);

    lblB = addText("B)", f);
    lblB->setDefaultTextColor(Qt::white);
    lblB->setZValue(40);
    lblB->setPos(48, 440);
    lblB->setVisible(false);

    lblC = addText("C)", f);
    lblC->setDefaultTextColor(Qt::white);
    lblC->setZValue(40);
    lblC->setPos(463, 301);
    lblC->setVisible(false);

    lblD = addText("D)", f);
    lblD->setDefaultTextColor(Qt::white);
    lblD->setZValue(40);
    lblD->setPos(463, 440);
    lblD->setVisible(false);
}

void JuegoArte::crearPromptResponder() {
    QFont f = fuentePixel;
    f.setPointSize(5);

    txtResponder = addText("", f);
    txtResponder->setDefaultTextColor(Qt::white);
    txtResponder->setZValue(120);
    txtResponder->setVisible(false);
}


bool JuegoArte::jugadorFrenteALetra(const QRectF &rectLetra) const {
    if (!j) return false;
    QRectF rj = j->sceneBoundingRect();

    QRectF frente(rectLetra.center().x() - 45,
                  rectLetra.bottom() + 2,
                  90,
                  35);
    return frente.intersects(rj);
}

QString JuegoArte::letraDesdeParcelaCercana() const {
    if (!j) return "";

    if (lblA && jugadorFrenteALetra(lblA->sceneBoundingRect()))
        return "A";
    if (lblB && jugadorFrenteALetra(lblB->sceneBoundingRect()))
        return "B";
    if (lblC && jugadorFrenteALetra(lblC->sceneBoundingRect()))
        return "C";
    if (lblD && jugadorFrenteALetra(lblD->sceneBoundingRect()))
        return "D";

    return "";
}

int JuegoArte::indiceCultivoDesdeLetra(const QString &letra) const {
    if (letra == "A") return 0;
    if (letra == "B") return 1;
    if (letra == "C") return 2;
    if (letra == "D") return 3;
    return 0;
}

void JuegoArte::actualizarPromptResponder() {
    if (!txtResponder || !j) return;

    txtResponder->setVisible(false);

    struct InfoLetra {
        QGraphicsTextItem *lbl;
        QString letra;
    } letras[] = {
        { lblA, "A" },
        { lblB, "B" },
        { lblC, "C" },
        { lblD, "D" }
    };

    for (const auto &info : letras) {
        if (!info.lbl) continue;

        QRectF r = info.lbl->sceneBoundingRect();
        if (jugadorFrenteALetra(r)) {

            txtResponder->setPlainText("[R] - CULTIVAR");

            QRectF br = txtResponder->boundingRect();
            qreal x = 0.0;

            if (info.letra == "A" || info.letra == "B") {
                x = r.center().x() + 2;
            } else {
                x = r.center().x() - br.width() + 14;
            }

            qreal y = r.bottom() + 6;

            QRectF sr = sceneRect();
            if (x < sr.left() + 8)
                x = sr.left() + 8;
            if (x + br.width() > sr.right() - 8)
                x = sr.right() - 8 - br.width();
            if (y + br.height() > sr.bottom() - 8)
                y = sr.bottom() - 8 - br.height();

            txtResponder->setPos(x, y);
            txtResponder->setVisible(true);
            break;
        }
    }
}

void JuegoArte::mostrarCultivoCorrecto(int indiceCultivo) {
    if (indiceCultivo < 0 || indiceCultivo >= 4) return;
    if (!cultivos[indiceCultivo]) return;

    cultivos[indiceCultivo]->setPixmap(QPixmap(rutasPlanta[indiceCultivo]));
    cultivos[indiceCultivo]->setVisible(true);
}

void JuegoArte::mostrarCultivoSecoTemporal(int indiceCultivo) {
    if (indiceCultivo < 0 || indiceCultivo >= 4) return;
    if (!cultivos[indiceCultivo]) return;

    cultivos[indiceCultivo]->setPixmap(QPixmap(rutasPlanta[indiceCultivo]));
    cultivos[indiceCultivo]->setVisible(true);

    indiceCultivoSecandose = indiceCultivo;
    timerSeca.start(800);
}

void JuegoArte::onTimerSecar() {
    if (indiceCultivoSecandose < 0 || indiceCultivoSecandose >= 4) return;
    if (!cultivos[indiceCultivoSecandose]) return;

    cultivos[indiceCultivoSecandose]->setPixmap(
        QPixmap(rutasPlantaSeca[indiceCultivoSecandose])
        );
    indiceCultivoSecandose = -1;
}

void JuegoArte::actualizarProximidad() {
    if (!j || !txtSalir) return;

    if (!juegoTerminado) {
        txtSalir->setVisible(false);
        return;
    }

    QRectF rj = j->sceneBoundingRect();
    QPointF centro = rj.center();
    bool cerca = zonaSalida.contains(centro);

    if (cerca) {
        qreal x = centro.x() - txtSalir->boundingRect().width() / 2.0;
        qreal y = rj.top() + 45 ;
        txtSalir->setPos(x, y);
        txtSalir->setVisible(true);
    } else {
        txtSalir->setVisible(false);
    }
}

void JuegoArte::procesarRespuesta(const QString &letraElegida, bool correcta) {
    if (!cola.hayPregunta()) return;

    puedeResponder = false;

    PreguntaArte p = cola.actual();
    QString a = p.opA;
    QString b = p.opB;
    QString c = p.opC;
    QString d = p.opD;

    auto verde = [](const QString &s){ return "<span style='color:#55ff55;'>" + s + "</span>"; };
    auto rojo  = [](const QString &s){ return "<span style='color:#ff5555;'>" + s + "</span>"; };

    if (correcta) {
        if (p.letraCorrecta == "A") a = verde(a);
        if (p.letraCorrecta == "B") b = verde(b);
        if (p.letraCorrecta == "C") c = verde(c);
        if (p.letraCorrecta == "D") d = verde(d);
        aciertos++;
    } else {
        if (letraElegida == "A") a = rojo(a);
        if (letraElegida == "B") b = rojo(b);
        if (letraElegida == "C") c = rojo(c);
        if (letraElegida == "D") d = rojo(d);

        if (p.letraCorrecta == "A") a = verde(p.opA);
        if (p.letraCorrecta == "B") b = verde(p.opB);
        if (p.letraCorrecta == "C") c = verde(p.opC);
        if (p.letraCorrecta == "D") d = verde(p.opD);
    }

    QString html;
    html += a + "<br><br>";
    html += b + "<br><br>";
    html += c + "<br><br>";
    html += d;
    txtOpciones->setHtml(html);

    int idxCultivo = indiceCultivoDesdeLetra(letraElegida);
    if (correcta) {
        mostrarCultivoCorrecto(idxCultivo);
    } else {
        mostrarCultivoSecoTemporal(idxCultivo);
    }

    preguntasRespondidas++;

    QTimer::singleShot(2000, this, [this]() {
        limpiarCultivos();

        cola.avanzar();

        if (cola.hayPregunta()) {
            mostrarPreguntaActual();
            puedeResponder = true;
        } else {
            bool gano = (aciertos == 5);
            mostrarMensajeFinalEnPanel(gano);
        }
    });
}

void JuegoArte::mostrarMensajeFinalEnPanel(bool gano) {
    puedeResponder = false;
    juegoTerminado = true;

    if (txtResponder) {
        txtResponder->setVisible(false);
    }
    if (txtOpciones) {
        txtOpciones->setHtml("");
        txtOpciones->setVisible(false);
    }

    const QString color = gano ? "#55ff55" : "#ff5555";
    const QString msg   = gano ? "<b>¡HAS GANADO!</b>"
                               : "<b>¡HAS PERDIDO!</b>";

    if (txtPregunta) {
        QString html =
            "<div style='text-align:center; line-height:190%; color:" + color + ";'>"
            "<span style='font-size:18px;'>"
            + msg + "</span>" "</div>";

        txtPregunta->setHtml(html);
        txtPregunta->setTextWidth(panelRect.width() - 24);

        qreal px = panelRect.x() + 12;
        qreal py = panelRect.y()
                   + (panelRect.height() - txtPregunta->boundingRect().height()) / 2.0;
        if (py < panelRect.y() + 8)
            py = panelRect.y() + 8;

        txtPregunta->setPos(px, py);
        txtPregunta->setVisible(true);
    }

    if (gano) {
        emit arteCompletadaPerfecta();
    }
}

void JuegoArte::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_R) {
        if (!cola.hayPregunta()) return;
        if (!puedeResponder) return;

        QString letra = letraDesdeParcelaCercana();
        if (letra.isEmpty()) return;

        PreguntaArte p = cola.actual();
        bool esCorrecta = (letra == p.letraCorrecta);

        procesarRespuesta(letra, esCorrecta);
        return;
    }

    if (event->key() == Qt::Key_E && juegoTerminado && j) {
        QPointF c = j->sceneBoundingRect().center();
        if (zonaSalida.contains(c)) {
            emit solicitarSalidaAPuertas();
            return;
        }
    }

    QGraphicsScene::keyPressEvent(event);
}


