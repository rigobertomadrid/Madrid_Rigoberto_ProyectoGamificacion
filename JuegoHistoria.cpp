#include "JuegoHistoria.h"
#include "Jugador.h"
#include <QFontDatabase>
#include <QPixmap>
#include <QKeyEvent>

JuegoHistoria::JuegoHistoria(QGraphicsView *vista, Jugador *jugador, const QString &rutaFondo, const QString &rutaColision, QObject *parent)
    : QGraphicsScene(parent), v(vista), j(jugador), rf(rutaFondo), rc(rutaColision) {
    connect(&relojProximidad, &QTimer::timeout,
            this, &JuegoHistoria::actualizarProximidad);

    connect(&relojProximidad, &QTimer::timeout,
            this, &JuegoHistoria::actualizarPromptTalar);

    relojProximidad.setInterval(40);
}

void JuegoHistoria::cargar() {
    cargarFuente();
    QPixmap p(rf);
    fondo = addPixmap(p);
    fondo->setZValue(0);

    setSceneRect(0, 0, 560, 680);
    colision = QImage(rc).convertToFormat(QImage::Format_RGBA8888);

    if (v) {
        v->setScene(this);
        v->setFixedSize(560, 680);
        v->setSceneRect(0, 0, 560, 680);
        v->setAlignment(Qt::AlignLeft | Qt::AlignTop);
        v->setTransform(QTransform());
        v->setFocusPolicy(Qt::StrongFocus);
    }

    crearPanelPreguntas();
    cargarPreguntas();
    mostrarPreguntaActual();
    crearTroncos();

    txtSalir = addText("[E] - SALIR", fuentePixel);
    txtSalir->setDefaultTextColor(Qt::white);
    txtSalir->setZValue(100);
    txtSalir->setVisible(false);

    preguntasRespondidas = 0;
    aciertos = 0;
    puedeResponder = true;
    juegoTerminado = false;

    relojProximidad.start();
    setFocus();

    QFont f = fuentePixel;
    f.setPointSize(6);
    txtTalar = addText("", f);
    txtTalar->setDefaultTextColor(Qt::white);
    txtTalar->setZValue(120);
    txtTalar->setVisible(false);

}

void JuegoHistoria::entrar(const QPointF &pos) {
    if (v) v->setScene(this);

    if (j && !items().contains(j)) {
        addItem(j);
    }
    if (j) {
        j->cambiarMascara(colision);
        j->aparecerEn(int(pos.x()), int(pos.y()));
        j->habilitarHacha(true);
    }

    zonaSalida = QRectF(pos.x() - 30, pos.y() - 20, 60, 40);
}

void JuegoHistoria::cargarFuente() {
    int id = QFontDatabase::addApplicationFont(":/Fonts/PressStart2P-Regular.ttf");
    if (id != -1) {
        QString family = QFontDatabase::applicationFontFamilies(id).value(0);
        fuentePixel = QFont(family, 6);
    } else {
        fuentePixel = QFont("Courier New", 6);
    }
}

void JuegoHistoria::crearPanelPreguntas() {
    const qreal x = 0.0;
    const qreal y = 560.0;
    const qreal w = 560.0;
    const qreal h = 120.0;
    panelRect = QRectF(x, y, w, h);

    panel = addRect(panelRect,
                    QPen(QColor(0,0,0), 6),
                    QBrush(QColor("#463a46")));
    panel->setZValue(50);

    QFont f = fuentePixel;
    f.setPointSize(6);

    txtPregunta = addText("", f);
    txtPregunta->setDefaultTextColor(Qt::white);
    txtPregunta->setTextWidth(w - 20);
    txtPregunta->setPos(x + 10, y + 5);
    txtPregunta->setZValue(60);

    txtOpciones = addText("", f);
    txtOpciones->setDefaultTextColor(Qt::white);
    txtOpciones->setTextWidth(w - 20);
    txtOpciones->setPos(x + 10, y + 35);
    txtOpciones->setZValue(60);
}

void JuegoHistoria::cargarPreguntas() {
    // 1
    PreguntaHistoria p1;
    p1.enunciado = "1. Despues del feudalismo medieval surge una nueva clase social conocida como:";
    p1.opA = "A) La monarquia.";
    p1.opB = "B) El mercantilismo.";
    p1.opC = "C) La burguesia.";
    p1.opD = "D) El proletariado.";
    p1.letraCorrecta = "C";
    cola.encolar(p1);

    // 2
    PreguntaHistoria p2;
    p2.enunciado = "2. El renacimiento supone una epoca de absolutismo y nacionalismos, con el nacimiento de monarquias europeas como:";
    p2.opA = "A) Grecia.";
    p2.opB = "B) Inglaterra.";
    p2.opC = "C) Yugoslavia.";
    p2.opD = "D) Egipto.";
    p2.letraCorrecta = "B";
    cola.encolar(p2);

    // 3
    PreguntaHistoria p3;
    p3.enunciado = "3. Antes del estado moderno, Italia estuvo dividida en ciudades-estado enfrentadas entre si, como:";
    p3.opA = "A) Florencia - Napoli.";
    p3.opB = "B) Amsterdam - Cracovia.";
    p3.opC = "C) Reims - Colonia.";
    p3.opD = "D) Milan - Lourdes.";
    p3.letraCorrecta = "A";
    cola.encolar(p3);

    // 4
    PreguntaHistoria p4;
    p4.enunciado = "4. La toma de Constantinopla (bloqueo de la ruta de la seda) ocurrio en lo que hoy es:";
    p4.opA = "A) Eslovaquia.";
    p4.opB = "B) Estambul en Turquia.";
    p4.opC = "C) Mesopotamia.";
    p4.opD = "D) Jerusalen.";
    p4.letraCorrecta = "B";
    cola.encolar(p4);

    // 5
    PreguntaHistoria p5;
    p5.enunciado = "5. Resurge el interes por Grecia y Roma y, junto al comercio y la innovacion, destacan:";
    p5.opA = "A) La imprenta y la brujula.";
    p5.opB = "B) La rueda y la escritura.";
    p5.opC = "C) Las maquinas de vapor y la produccion en masa.";
    p5.opD = "D) La polvora y la rueda.";
    p5.letraCorrecta = "A";
    cola.encolar(p5);
}

void JuegoHistoria::mostrarPreguntaActual() {
    if (!cola.hayPregunta()) return;
    PreguntaHistoria p = cola.actual();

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

void JuegoHistoria::crearTroncos() {
    QPixmap p(rutaTroncoNormal);

    QPointF centros[4] = {
        QPointF( 92, 395),
        QPointF(203, 288),
        QPointF(356, 288),
        QPointF(468, 395)
    };

    troncoA = addPixmap(p);
    troncoA->setOffset(-p.width()/2.0, -p.height()/2.0);
    troncoA->setPos(centros[0]);
    troncoA->setZValue(10);

    troncoB = addPixmap(p);
    troncoB->setOffset(-p.width()/2.0, -p.height()/2.0);
    troncoB->setPos(centros[1]);
    troncoB->setZValue(10);

    troncoC = addPixmap(p);
    troncoC->setOffset(-p.width()/2.0, -p.height()/2.0);
    troncoC->setPos(centros[2]);
    troncoC->setZValue(10);

    troncoD = addPixmap(p);
    troncoD->setOffset(-p.width()/2.0, -p.height()/2.0);
    troncoD->setPos(centros[3]);
    troncoD->setZValue(10);
}

void JuegoHistoria::resetearTroncos() {
    QPixmap p(rutaTroncoNormal);
    if (troncoA) troncoA->setPixmap(p);
    if (troncoB) troncoB->setPixmap(p);
    if (troncoC) troncoC->setPixmap(p);
    if (troncoD) troncoD->setPixmap(p);
}

bool JuegoHistoria::jugadorFrenteATronco(const QRectF &troncoRect) const {
    if (!j) return false;
    QRectF rj = j->sceneBoundingRect();

    QRectF frente(troncoRect.center().x() - 45,
                  troncoRect.bottom() + 2,
                  90,
                  35);
    return frente.intersects(rj);
}

QString JuegoHistoria::letraDesdeTroncoCercano() const {
    if (!j) return "";

    if (troncoA && jugadorFrenteATronco(troncoA->sceneBoundingRect()))
        return "A";
    if (troncoB && jugadorFrenteATronco(troncoB->sceneBoundingRect()))
        return "B";
    if (troncoC && jugadorFrenteATronco(troncoC->sceneBoundingRect()))
        return "C";
    if (troncoD && jugadorFrenteATronco(troncoD->sceneBoundingRect()))
        return "D";

    return "";
}

int JuegoHistoria::indiceTroncoDesdeLetra(const QString &letra) const {
    if (letra == "A") return 0;
    if (letra == "B") return 1;
    if (letra == "C") return 2;
    if (letra == "D") return 3;
    return 0;
}

void JuegoHistoria::actualizarPromptTalar() {
    if (!txtTalar || !j) return;

    txtTalar->setVisible(false);

    QRectF areaGolpe = j->areaGolpeHacha();

    QGraphicsPixmapItem* troncosArray[] = { troncoA, troncoB, troncoC, troncoD };

    for (QGraphicsPixmapItem* tronco : troncosArray) {
        if (!tronco) continue;

        QRectF rectTronco = tronco->sceneBoundingRect();

        if (areaGolpe.intersects(rectTronco)) {
            txtTalar->setPlainText("[Q] - TALAR");

            QRectF br = txtTalar->boundingRect();
            qreal x = rectTronco.center().x() - br.width() / 2.0;
            qreal y = rectTronco.top() - 18;

            txtTalar->setPos(x, y);
            txtTalar->setVisible(true);
            return;
        }
    }
}

void JuegoHistoria::procesarRespuesta(const QString &letraElegida, bool correcta) {
    if (!cola.hayPregunta()) return;

    puedeResponder = false;

    PreguntaHistoria p = cola.actual();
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

    int idx = indiceTroncoDesdeLetra(letraElegida);
    QGraphicsPixmapItem *tronco = nullptr;
    switch (idx) {
    case 0: tronco = troncoA; break;
    case 1: tronco = troncoB; break;
    case 2: tronco = troncoC; break;
    case 3: tronco = troncoD; break;
    }

    if (tronco) {
        if (correcta) {
            if (letraElegida == "D")
                tronco->setPixmap(QPixmap(rutaTroncoCortadoIzq));
            else
                tronco->setPixmap(QPixmap(rutaTroncoCortadoDer));
        } else {
            tronco->setPixmap(QPixmap(rutaTroncoHacha));
        }
    }

    preguntasRespondidas++;

    QTimer::singleShot(2200, this, [this]() {
        resetearTroncos();

        cola.avanzar();

        if (cola.hayPregunta()) {
            mostrarPreguntaActual();
            puedeResponder = true;
        } else {
            juegoTerminado = true;
            bool gano = (aciertos == 5);
            mostrarMensajeFinalEnPanel(gano);
            j->habilitarHacha(false);
        }
    });
}

void JuegoHistoria::mostrarMensajeFinalEnPanel(bool gano) {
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
        emit historiaCompletadaPerfecta();
    }
}

void JuegoHistoria::actualizarProximidad() {
    if (!j || !txtSalir) return;

    if (!juegoTerminado) {
        txtSalir->setVisible(false);
        return;
    }

    QRectF rj = j->sceneBoundingRect();
    QPointF centro = rj.center();
    bool cerca = zonaSalida.contains(centro);

    if (cerca) {
        txtSalir->setPos(centro.x() - txtSalir->boundingRect().width()/2.0,
                         rj.bottom() + 6);
        txtSalir->setVisible(true);
    } else {
        txtSalir->setVisible(false);
    }
}

void JuegoHistoria::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Q) {
        if (!cola.hayPregunta()) return;
        if (!puedeResponder) return;

        QString letra = letraDesdeTroncoCercano();
        if (letra.isEmpty()) return;

        if (j) {
            j->reproducirAtaqueHacha();
        }

        PreguntaHistoria p = cola.actual();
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
