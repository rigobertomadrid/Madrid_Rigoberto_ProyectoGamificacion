#include "JuegoLabRene.h"
#include "Jugador.h"

#include <QGraphicsView>
#include <QGraphicsPixmapItem>
#include <QGraphicsRectItem>
#include <QGraphicsTextItem>
#include <QGraphicsSceneMouseEvent>
#include <QKeyEvent>
#include <QFontDatabase>
#include <QBrush>
#include <QPen>
#include <QPainter>
#include <QtMath>
#include <QTimer>

JuegoLabRene::JuegoLabRene(QGraphicsView *vista, Jugador *jugador, const QString &rutaFondo, const QString &rutaColision, QObject *parent)
    : QGraphicsScene(parent), v(vista), j(jugador), rf(rutaFondo), rc(rutaColision) {
    connect(&relojProximidadLocal, &QTimer::timeout,
            this, &JuegoLabRene::actualizarProximidad);
    relojProximidadLocal.setInterval(40);

    connect(&relojAnimRene, &QTimer::timeout,
            this, &JuegoLabRene::actualizarAnimRene);
    relojAnimRene.setInterval(350);
}

void JuegoLabRene::cargar() {
    int id = QFontDatabase::addApplicationFont(":/Fonts/PressStart2P-Regular.ttf");
    if (id != -1) {
        QString family = QFontDatabase::applicationFontFamilies(id).value(0);
        fuentePixel = QFont(family, 6);
    } else {
        fuentePixel = QFont("Courier New", 6);
    }

    setSceneRect(0, 0, 750, 610);

    QPixmap pFondo(rf);
    if (pFondo.isNull()) {
        qWarning("No se pudo cargar JuegoLabRene.png");
        return;
    }

    if (!fondoItem)
        fondoItem = addPixmap(pFondo);
    else
        fondoItem->setPixmap(pFondo);

    fondoItem->setZValue(0);
    fondoItem->setPos(0, 110);

    prepararMascara();

    if (v) {
        v->setScene(this);
        v->setFixedSize(750, 610);
        v->setSceneRect(sceneRect());
        v->setAlignment(Qt::AlignLeft | Qt::AlignTop);
        v->setFrameShape(QFrame::NoFrame);
        v->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        v->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
        v->setFocusPolicy(Qt::StrongFocus);
    }

    crearPanelPregunta();
    crearNPCyMesas();
    cargarPreguntas();

    txtPrompt = addText("", fuentePixel);
    txtPrompt->setDefaultTextColor(Qt::white);
    txtPrompt->setZValue(400);
    txtPrompt->setVisible(false);

    relojProximidadLocal.start();
    relojAnimRene.start();
}

void JuegoLabRene::prepararMascara() {
    QImage base(rc);
    if (base.isNull()) {
        qWarning("No se pudo cargar JuegoLabReneCol.png");
        return;
    }
    base = base.convertToFormat(QImage::Format_RGBA8888);

    QImage grande(750, 610, QImage::Format_RGBA8888);
    grande.fill(Qt::transparent);

    QPainter p(&grande);
    p.drawImage(0, 110, base);
    p.end();

    colision = grande;
}

void JuegoLabRene::crearPanelPregunta() {
    const qreal px = 0;
    const qreal py = 0;
    const qreal pw = 750;
    const qreal ph = 110;

    panelRect = QRectF(px, py, pw, ph);

    panel = addRect(panelRect,
                    QPen(Qt::NoPen),
                    QBrush(QColor("#835b31")));
    panel->setZValue(150);
    panel->setVisible(false);

    QFont f = fuentePixel;
    f.setPointSize(6);

    txtNombre = addText("Rene Descartes:", f);
    txtNombre->setDefaultTextColor(Qt::white);
    txtNombre->setPos(px + 8, py + 4);
    txtNombre->setZValue(151);
    txtNombre->setVisible(false);

    txtPregunta = addText("", f);
    txtPregunta->setDefaultTextColor(Qt::white);
    txtPregunta->setTextWidth(pw - 32);
    txtPregunta->setPos(px + 8, py + 22);
    txtPregunta->setZValue(151);
    txtPregunta->setVisible(false);

    for (int i = 0; i < 4; ++i) {
        txtOpciones[i] = addText("", f);
        txtOpciones[i]->setDefaultTextColor(Qt::white);
        txtOpciones[i]->setTextWidth(pw - 32);
        txtOpciones[i]->setPos(px + 16, py + 42 + i * 16);
        txtOpciones[i]->setZValue(151);
        txtOpciones[i]->setVisible(false);
    }
}

void JuegoLabRene::crearNPCyMesas() {
    const qreal offsetY = 110.0;

    framesReneIdle.clear();
    QPixmap r0(":/Images/InactivoReneDescartes/inactivoRene_up.png");
    QPixmap r1(":/Images/InactivoReneDescartes/inactivoRene_up1.png");
    if (!r0.isNull()) framesReneIdle.push_back(r0);
    if (!r1.isNull()) framesReneIdle.push_back(r1);
    if (framesReneIdle.isEmpty()) return;

    reneItem = addPixmap(framesReneIdle[0]);
    reneItem->setZValue(50);

    const qreal alfX = 345;
    const qreal alfY = 214;
    const qreal alfW = 80.3;
    const qreal alfH = 70.3;

    QRectF rR = reneItem->boundingRect();
    qreal xR = alfX + (alfW - rR.width()) / 2.0;
    qreal yR = alfY + (alfH - rR.height()) / 2.0;
    reneItem->setPos(xR, yR);

    QPixmap pA(":/Images/MiniJuegoLabDescartes/ObjetosMesaA.png");
    QPixmap pB(":/Images/MiniJuegoLabDescartes/ObjetosMesaB.png");
    QPixmap pC(":/Images/MiniJuegoLabDescartes/ObjetosMesaC.png");
    QPixmap pD(":/Images/MiniJuegoLabDescartes/ObjetosMesaD.png");

    mesaA = addPixmap(pA);
    mesaA->setPos(210.4, 192.4 + offsetY);
    mesaA->setZValue(20);

    mesaB = addPixmap(pB);
    mesaB->setPos(121.2, 288.2 + offsetY);
    mesaB->setZValue(20);

    mesaC = addPixmap(pC);
    mesaC->setPos(495.1, 193.0 + offsetY);
    mesaC->setZValue(20);

    mesaD = addPixmap(pD);
    mesaD->setPos(559.9, 284.3 + offsetY);
    mesaD->setZValue(20);

    zonaPuerta = QRectF(375, 520, 25.7, 22.5);
}

void JuegoLabRene::cargarPreguntas()
{
    preguntas.clear();

    // 1
    {
        PreguntaRene q;
        q.texto =
            "1. Son los pasos o razones de la duda metodica:";
        q.opA = "Los sentidos nos enganan.";
        q.opB = "La existencia del genio maligno.";
        q.opC = "Imposibilidad para diferenciar la vigilia del sueno.";
        q.opD = "Todas son correctas.";
        q.indiceCorrecta = 3;
        preguntas.append(q);
    }

    // 2
    {
        PreguntaRene q;
        q.texto =
            "2. Una de las siguientes es considerada de las cuatro reglas "
            "del metodo en Descartes:";
        q.opA = "Hipotesis.";
        q.opB = "Deduccion.";
        q.opC = "Evidencia.";
        q.opD = "Induccion.";
        q.indiceCorrecta = 2;
        preguntas.append(q);
    }

    // 3
    {
        PreguntaRene q;
        q.texto =
            "3. En relacion con los datos experimentales que otorgan los "
            "sentidos en el conocimiento, Descartes define:";
        q.opA = "Los sentidos son una fuente confiable para conocer.";
        q.opB = "Desconfianza de lo que los sentidos nos proporcionan.";
        q.opC = "Los sentidos son complementarios.";
        q.opD = "Los sentidos son determinantes.";
        q.indiceCorrecta = 1;
        preguntas.append(q);
    }

    // 4
    {
        PreguntaRene q;
        q.texto =
            "4. Solo debemos aceptar como verdadero aquel conocimiento que "
            "sea EVIDENTE, CLARO Y DISTINTO:";
        q.opA = "Rene Descartes.";
        q.opB = "David Hume.";
        q.opC = "George Berkeley.";
        q.opD = "Aristoteles.";
        q.indiceCorrecta = 0;
        preguntas.append(q);
    }

    // 5
    {
        PreguntaRene q;
        q.texto =
            "5. En cuanto a la certeza del conocimiento, Rene Descartes "
            "afirma lo siguiente:";
        q.opA = "Es preciso dudar.";
        q.opB = "Debemos confiar ciegamente.";
        q.opC = "Nada es importante.";
        q.opD = "Todo es posible.";
        q.indiceCorrecta = 0;
        preguntas.append(q);
    }

    indicePreguntaActual = 0;
    preguntaActiva = false;
    puedeResponder = false;
    respuestasCorrectas = 0;
    juegoTerminado = false;
}

void JuegoLabRene::entrar(const QPointF &posJugadorPuerta) {
    if (!j) return;

    if (!items().contains(j))
        addItem(j);

    j->cambiarMascara(colision);
    j->aparecerEn(int(posJugadorPuerta.x()), int(posJugadorPuerta.y()));
    j->establecerDireccion(Direccion::Arriba);

    panelVisible = false;
    if (panel) panel->setVisible(false);
    if (txtNombre) txtNombre->setVisible(false);
    if (txtPregunta) txtPregunta->setVisible(false);
    for (int i = 0; i < 4; ++i)
        if (txtOpciones[i]) txtOpciones[i]->setVisible(false);

    cargarPreguntas();

    relojProximidadLocal.start();
    relojAnimRene.start();
}

void JuegoLabRene::actualizarAnimRene() {
    if (!reneItem || framesReneIdle.isEmpty()) return;
    indiceFrameRene = (indiceFrameRene + 1) % framesReneIdle.size();
    reneItem->setPixmap(framesReneIdle[indiceFrameRene]);
}

bool JuegoLabRene::jugadorCercaDeRene() const {
    if (!j || !reneItem) return false;
    QRectF rj = j->sceneBoundingRect();
    QRectF rr = reneItem->sceneBoundingRect();
    QRectF zona = rr.adjusted(-20, -10, 20, 20);
    return zona.intersects(rj);
}

QGraphicsPixmapItem *JuegoLabRene::mesaCercana() const {
    if (!j) return nullptr;
    QRectF rj = j->sceneBoundingRect();

    auto cerca = [&](QGraphicsPixmapItem *m) -> bool {
        if (!m) return false;
        QRectF z = m->sceneBoundingRect().adjusted(-10,-10,10,10);
        return z.intersects(rj);
    };

    if (cerca(mesaA)) return mesaA;
    if (cerca(mesaB)) return mesaB;
    if (cerca(mesaC)) return mesaC;
    if (cerca(mesaD)) return mesaD;
    return nullptr;
}

int JuegoLabRene::indiceMesaPorItem(QGraphicsPixmapItem *item) const {
    if (item == mesaA) return 0;
    if (item == mesaB) return 1;
    if (item == mesaC) return 2;
    if (item == mesaD) return 3;
    return -1;
}

void JuegoLabRene::mostrarPrompt(const QString &texto, const QRectF &ref) {
    if (!txtPrompt) return;
    txtPrompt->setPlainText(texto);
    qreal x = ref.center().x() - txtPrompt->boundingRect().width() / 2.0;
    qreal y = ref.top() - 24;
    txtPrompt->setPos(x, y);
    txtPrompt->setVisible(true);
}

void JuegoLabRene::ocultarPrompt() {
    if (txtPrompt) txtPrompt->setVisible(false);
}

void JuegoLabRene::actualizarProximidad()
{
    if (!j) {
        ocultarPrompt();
        return;
    }

    ocultarPrompt();
    QRectF rj = j->sceneBoundingRect();

    if (juegoTerminado) {
        if (zonaPuerta.adjusted(-10,-10,10,10).intersects(rj)) {
            mostrarPrompt("[E] - SALIR", rj);
        }
        return;
    }

    if (!preguntaActiva && jugadorCercaDeRene()) {
        mostrarPrompt("[E] - HABLAR", rj);
        return;
    }

    if (preguntaActiva) {
        QGraphicsPixmapItem *m = mesaCercana();
        if (m) {
            int idx = indiceMesaPorItem(m);
            if (idx >= 0 && idx < 4) {
                QString t = "[R] - RESPONDER\n" + etiquetaMesa[idx];
                mostrarPrompt(t, rj);
            }
        }
    }
}

void JuegoLabRene::mostrarPreguntaActual() {
    if (!panel || !txtPregunta) return;
    if (indicePreguntaActual < 0 || indicePreguntaActual >= preguntas.size())
        return;

    const PreguntaRene &p = preguntas[indicePreguntaActual];

    panelVisible = true;
    panel->setVisible(true);
    if (txtNombre)   txtNombre->setVisible(true);
    if (txtPregunta) txtPregunta->setVisible(true);
    for (int i = 0; i < 4; ++i)
        if (txtOpciones[i]) txtOpciones[i]->setVisible(true);

    txtPregunta->setPlainText(p.texto);

    // Opciones de esta pregunta
    txtOpciones[0]->setPlainText("A) " + p.opA);
    txtOpciones[1]->setPlainText("B) " + p.opB);
    txtOpciones[2]->setPlainText("C) " + p.opC);
    txtOpciones[3]->setPlainText("D) " + p.opD);
}

void JuegoLabRene::procesarRespuestaMesa(int indiceMesa) {

    if (indicePreguntaActual < 0 || indicePreguntaActual >= preguntas.size())
        return;

    const PreguntaRene &p = preguntas[indicePreguntaActual];

    auto verde = [](const QString &s){
        return "<span style='color:#55ff55;'>" + s + "</span>";
    };
    auto rojo = [](const QString &s){
        return "<span style='color:#ff5555;'>" + s + "</span>";
    };

    QString a = "A) " + p.opA;
    QString b = "B) " + p.opB;
    QString c = "C) " + p.opC;
    QString d = "D) " + p.opD;

    bool correcta = (indiceMesa == p.indiceCorrecta);
    if (correcta)
        ++respuestasCorrectas;

    if (indiceMesa == 0) a = correcta ? verde(a) : rojo(a);
    if (indiceMesa == 1) b = correcta ? verde(b) : rojo(b);
    if (indiceMesa == 2) c = correcta ? verde(c) : rojo(c);
    if (indiceMesa == 3) d = correcta ? verde(d) : rojo(d);

    if (!correcta) {
        if (p.indiceCorrecta == 0) a = verde("A) " + p.opA);
        if (p.indiceCorrecta == 1) b = verde("B) " + p.opB);
        if (p.indiceCorrecta == 2) c = verde("C) " + p.opC);
        if (p.indiceCorrecta == 3) d = verde("D) " + p.opD);
    }

    txtOpciones[0]->setHtml(a);
    txtOpciones[1]->setHtml(b);
    txtOpciones[2]->setHtml(c);
    txtOpciones[3]->setHtml(d);

    preguntaActiva = false;
    puedeResponder = false;

    indicePreguntaActual++;

    if (indicePreguntaActual >= preguntas.size()) {
        juegoTerminado = true;

        QTimer::singleShot(1200, this, [this]() {
            for (int i = 0; i < 4; ++i)
                if (txtOpciones[i]) txtOpciones[i]->setVisible(false);

            QString msg = QString(
                              "<b>¡HAS TERMINADO TODAS LAS PREGUNTAS!</b><br><br>"
                              "<b>ACIERTOS: %1 de %2</b><br><br>"
                              "<b>VE A LA PUERTA Y PULSA E PARA SALIR.</b>")
                              .arg(respuestasCorrectas)
                              .arg(preguntas.size());

            if (txtPregunta)
                txtPregunta->setHtml(msg);

            emit juegoCompletado(respuestasCorrectas == preguntas.size());
        });
    } else {
        if (txtPregunta)
            txtPregunta->setHtml(
                "<b>Ve a la mesa correcta y luego vuelve a hablar conmigo.</b>");
    }
}

void JuegoLabRene::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_E) {
        if (!j) {
            QGraphicsScene::keyPressEvent(event);
            return;
        }

        QRectF rj = j->sceneBoundingRect();

        if (juegoTerminado) {
            if (zonaPuerta.adjusted(-10,-10,10,10).intersects(rj)) {
                emit solicitarSalidaALobby();
                event->accept();
                return;
            }
            QGraphicsScene::keyPressEvent(event);
            return;
        }

        if (jugadorCercaDeRene()) {
            if (!preguntaActiva && indicePreguntaActual < preguntas.size()) {
                preguntaActiva = true;
                puedeResponder = true;
                mostrarPreguntaActual();
            }
            event->accept();
            return;
        }

        QGraphicsScene::keyPressEvent(event);
        return;
    }

    if (event->key() == Qt::Key_R) {
        if (!j || !preguntaActiva || !puedeResponder || juegoTerminado) {
            QGraphicsScene::keyPressEvent(event);
            return;
        }

        QGraphicsPixmapItem *m = mesaCercana();
        if (!m) {
            QGraphicsScene::keyPressEvent(event);
            return;
        }

        int idx = indiceMesaPorItem(m);
        if (idx >= 0) {
            procesarRespuestaMesa(idx);
            event->accept();
            return;
        }

        QGraphicsScene::keyPressEvent(event);
        return;
    }

    QGraphicsScene::keyPressEvent(event);
}
