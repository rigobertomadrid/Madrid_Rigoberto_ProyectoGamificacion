#include "JuegoPolitica.h"
#include "Jugador.h"
#include <QFontDatabase>
#include <QPixmap>
#include <QKeyEvent>

JuegoPolitica::JuegoPolitica(QGraphicsView *vista, Jugador *jugador, const QString &rutaFondo, const QString &rutaColision, QObject *parent)
    : QGraphicsScene(parent), v(vista), j(jugador), rf(rutaFondo), rc(rutaColision) {
    connect(&timerFlecha, &QTimer::timeout, this, &JuegoPolitica::avanzarFlecha);
    timerFlecha.setInterval(16);
}

void JuegoPolitica::cargar() {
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

    crearPanelPreguntasPolitica();
    cargarPreguntas();
    mostrarPreguntaActual();
    crearDianas();

    txtSalir = addText("[E] - SALIR", fuentePixel);
    txtSalir->setDefaultTextColor(Qt::white);
    txtSalir->setZValue(60);
    txtSalir->setVisible(false);

    connect(&relojProximidad, &QTimer::timeout, this, &JuegoPolitica::actualizarProximidad);
    relojProximidad.start(40);

    disparoPermitido = true;
    aciertos = 0;
    respondidas = 0;
    setFocus();
}

void JuegoPolitica::entrar(const QPointF &pos) {
    if (v) v->setScene(this);

    if (j && !items().contains(j)) {
        addItem(j);
    }

    if (j) {
        j->cambiarMascara(colision);
        j->aparecerEn(int(pos.x()), int(pos.y()));
        j->habilitarArco(true);
        connect(j, &Jugador::disparoArco, this, &JuegoPolitica::onDisparoArco, Qt::UniqueConnection);
        zonaSalida = QRectF(pos.x() - 80, 480, 160, 80);
        juegoTerminado=false;
    }
}

void JuegoPolitica::cargarFuente()
{
    int id = QFontDatabase::addApplicationFont(":/Fonts/PressStart2P-Regular.ttf");
    if (id != -1) {
        QString family = QFontDatabase::applicationFontFamilies(id).value(0);
        fuentePixel = QFont(family, 6);
    } else {
        fuentePixel = QFont("Courier New", 6);
    }
}

void JuegoPolitica::crearPanelPreguntasPolitica() {
    const qreal x = 41.0;
    const qreal y = 42.0;
    const qreal w = 480.0;
    const qreal h = 112.0;
    panelRect = QRectF(x, y, w, h);

    QPainterPath path;
    path.addRoundedRect(QRectF(x, y, w, h), 10, 10);

    panelPreg = addPath(
        path,
        QPen(QColor(0,0,0), 4),
        QBrush(QColor(0,0,0,185))
        );
    panelPreg->setZValue(50);

    txtPregunta = addText("", fuentePixel);
    txtPregunta->setDefaultTextColor(Qt::white);
    txtPregunta->setPos(x + 8, y + 4);
    txtPregunta->setTextWidth(w - 16);
    txtPregunta->setZValue(60);

    txtOpciones = addText("", fuentePixel);
    txtOpciones->setDefaultTextColor(Qt::white);
    txtOpciones->setPos(x + 8, y + 34);
    txtOpciones->setTextWidth(w - 16);
    txtOpciones->setZValue(60);
}

void JuegoPolitica::cargarPreguntas() {
    // 1
    PreguntaPolitica p1;
    p1.enunciado = "1. Durante el renacimiento, el modelo de gobierno es uno de los siguientes:";
    p1.opA = "A) Monarquia absoluta.";
    p1.opB = "B) Tirania republicana.";
    p1.opC = "C) Democracia participativa.";
    p1.opD = "D) Liberalismo politico.";
    p1.letraCorrecta = "A";
    cola.encolar(p1);

    // 2
    PreguntaPolitica p2;
    p2.enunciado = "2. De los siguientes acontecimientos, seleccione el que inicia el periodo moderno:";
    p2.opA = "A) Toma de Constantinopla.";
    p2.opB = "B) Tratado de paz de Westfalia.";
    p2.opC = "C) Toma de la Bastilla.";
    p2.opD = "D) La ruta de la seda.";
    p2.letraCorrecta = "B";
    cola.encolar(p2);

    // 3
    PreguntaPolitica p3;
    p3.enunciado = "3. Durante el siglo XV, la sociedad se estratifica en tres estamentos definidos:";
    p3.opA = "A) Clase media, baja y alta.";
    p3.opB = "B) Nobleza, clero y estado llano.";
    p3.opC = "C) Artesanos, guardianes y gobernantes.";
    p3.opD = "D) Burguesia, campesinado y gremios.";
    p3.letraCorrecta = "B";
    cola.encolar(p3);

    // 4
    PreguntaPolitica p4;
    p4.enunciado = "4. Aparece el realismo politico, basado en un orden establecido y recomendaciones de gobernar:";
    p4.opA = "A) Tomas Moro.";
    p4.opB = "B) Jean Bodin.";
    p4.opC = "C) Nicolas Maquiavelo.";
    p4.opD = "D) Erasmo de Rotterdam.";
    p4.letraCorrecta = "C";
    cola.encolar(p4);

    // 5
    PreguntaPolitica p5;
    p5.enunciado = "5. Terminada la Edad Media, en politica resulta que:";
    p5.opA = "A) La Iglesia resalta su poder.";
    p5.opB = "B) La Iglesia pierde el papel rector en la politica.";
    p5.opC = "C) La Iglesia evangelica se posiciona en la politica.";
    p5.opD = "D) La politica desaparece.";
    p5.letraCorrecta = "B";
    cola.encolar(p5);
}

void JuegoPolitica::mostrarPreguntaActual() {
    if (!cola.hayPregunta()) return;
    PreguntaPolitica p = cola.actual();

    if (txtPregunta) {
        QString htmlPregunta = "<div style='line-height:170%;'>" + p.enunciado + "</div>";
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

void JuegoPolitica::crearDianas() {
    QPixmap pd(rutaDianaNormal);

    dianaA = addPixmap(pd);
    dianaB = addPixmap(pd);
    dianaC = addPixmap(pd);
    dianaD = addPixmap(pd);

    dianaA->setZValue(5);
    dianaB->setZValue(5);
    dianaC->setZValue(5);
    dianaD->setZValue(5);

    const qreal y = 210;
    dianaA->setPos(42, y);
    dianaB->setPos(163, y);
    dianaC->setPos(285, y);
    dianaD->setPos(407, y);
}

void JuegoPolitica::resetearDianas() {
    if (dianaA) dianaA->setPixmap(QPixmap(rutaDianaNormal));
    if (dianaB) dianaB->setPixmap(QPixmap(rutaDianaNormal));
    if (dianaC) dianaC->setPixmap(QPixmap(rutaDianaNormal));
    if (dianaD) dianaD->setPixmap(QPixmap(rutaDianaNormal));
}

QString JuegoPolitica::letraDesdeDiana(QGraphicsPixmapItem *d) const {
    if (d == dianaA) return "A";
    if (d == dianaB) return "B";
    if (d == dianaC) return "C";
    if (d == dianaD) return "D";
    return "";
}

QGraphicsPixmapItem* JuegoPolitica::dianaDesdeX(qreal xFlecha) {
    for (QGraphicsPixmapItem *d : {dianaA, dianaB, dianaC, dianaD}) {
        if (!d) continue;
        QRectF r = d->sceneBoundingRect();
        r.adjust(-8, 0, +8, 0);
        if (r.left() <= xFlecha && xFlecha <= r.right())
            return d;
    }

    QGraphicsPixmapItem *masCercana = nullptr;
    qreal mejor = 1e9;
    for (QGraphicsPixmapItem *d : {dianaA, dianaB, dianaC, dianaD}) {
        if (!d) continue;
        qreal centroX = d->sceneBoundingRect().center().x();
        qreal dist = std::abs(centroX - xFlecha);
        if (dist < mejor) {
            mejor = dist;
            masCercana = d;
        }
    }
    return masCercana;
}

void JuegoPolitica::onDisparoArco(const QPointF &pSalida) {
    if (!disparoPermitido) return;
    if (!cola.hayPregunta()) return;

    if (!flechaItem) {
        flechaItem = addPixmap(QPixmap(":/Images/MiniJuegoPolitica/Flecha.png"));
    } else {
        flechaItem->setPixmap(QPixmap(":/Images/MiniJuegoPolitica/Flecha.png"));
    }

    flechaItem->setVisible(true);

    flechaItem->setZValue(8);
    flechaItem->setPos(pSalida);
    xFlechaFijo = pSalida.x();

    dianaObjetivo = dianaDesdeX(xFlechaFijo);

    velFlecha = QPointF(0, -7.0);
    flechaEnVuelo = true;
    disparoPermitido = false;
    timerFlecha.start();
}

void JuegoPolitica::avanzarFlecha() {
    if (!flechaEnVuelo || !flechaItem) return;

    flechaItem->moveBy(velFlecha.x(), velFlecha.y());
    flechaItem->setX(xFlechaFijo);

    if (dianaObjetivo) {
        qreal yFlecha = flechaItem->y();
        qreal yDianaImpacto = dianaObjetivo->y() + 18;

        if (yFlecha <= yDianaImpacto) {
            flechaItem->setY(yDianaImpacto);
            flechaEnVuelo = false;
            timerFlecha.stop();

            QString letra = letraDesdeDiana(dianaObjetivo);
            PreguntaPolitica p = cola.actual();
            bool correcta = (letra == p.letraCorrecta);
            procesarRespuesta(letra, correcta);
            return;
        }
    }

    if (flechaItem->y() < -20) {
        flechaItem->setVisible(false);
        flechaEnVuelo = false;
        timerFlecha.stop();
    }
}

void JuegoPolitica::procesarRespuesta(const QString &letraElegida, bool correcta) {
    if (!cola.hayPregunta()) return;

    PreguntaPolitica p = cola.actual();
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


        if (dianaObjetivo)
            dianaObjetivo->setPixmap(QPixmap(rutaDianaRota));
    }
    respondidas++;

    QString html;
    html += a + "<br><br>";
    html += b + "<br><br>";
    html += c + "<br><br>";
    html += d;

    txtOpciones->setHtml(html);
    disparoPermitido = false;

    QTimer::singleShot(2500, this, [this](){
        prepararSiguientePregunta();
    });
}

void JuegoPolitica::prepararSiguientePregunta() {
    if (flechaItem) {
        flechaItem->setVisible(false);
        flechaItem->setPos(-200, -200);
    }
    flechaEnVuelo = false;
    dianaObjetivo = nullptr;
    resetearDianas();

    if (respondidas >= 5) {
        mostrarMensajeFinalEnPanel(aciertos == 5);
        return;
    }

    cola.avanzar();
    disparoPermitido = true;
    if (cola.hayPregunta()) {
        mostrarPreguntaActual();
    }
}

void JuegoPolitica::mostrarMensajeFinalEnPanel(bool gano) {
    juegoTerminado = true;
    disparoPermitido = false;
    if (j) j->habilitarArco(false);

    if (txtOpciones) { txtOpciones->setHtml(""); txtOpciones->setVisible(false); }

    const QString color = gano ? "#55ff55" : "#ff5555";
    const QString msg = gano
                            ? "<b>¡HAS GANADO!</b>"
                            : "<b>¡HAS PERDIDO!</b>";

    if (txtPregunta) {
        QString html = "<div style='text-align:center; line-height:190%; color:" + color + ";'>"
                       "<span style='font-size:18px;'>"
                       + msg + "</div>";
        txtPregunta->setHtml(html);
        txtPregunta->setTextWidth(panelRect.width() - 24);

        qreal px = panelRect.x() + 12;
        qreal py = panelRect.y() + (panelRect.height() - txtPregunta->boundingRect().height())/2.0;
        if (py < panelRect.y() + 8) py = panelRect.y() + 8;
        txtPregunta->setPos(px, py);
        txtPregunta->setVisible(true);
    }
    if (gano) emit politicaCompletadaPerfecta();
}

void JuegoPolitica::actualizarProximidad() {
    if (!juegoTerminado || !j) { if (txtSalir) txtSalir->setVisible(false); return; }

    QRectF rj = j->sceneBoundingRect();
    QPointF c = rj.center();
    bool cerca = zonaSalida.contains(c);

    if (txtSalir) {
        if (cerca) {
            txtSalir->setPos(c.x() - txtSalir->boundingRect().width()/2.0, rj.top() - 18);
            txtSalir->setVisible(true);
        } else {
            txtSalir->setVisible(false);
        }
    }
}

void JuegoPolitica::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_E && juegoTerminado && j) {
        QPointF c = j->sceneBoundingRect().center();
        if (zonaSalida.contains(c)) {
            emit solicitarSalidaAPuertas();
            return;
        }
    }
    if (event->key() == Qt::Key_Q) {
        if (j) j->reproducirAtaqueArco();
        return;
    }
    QGraphicsScene::keyPressEvent(event);
}
