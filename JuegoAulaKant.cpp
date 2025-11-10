#include "JuegoAulaKant.h"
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

JuegoAulaKant::JuegoAulaKant(QGraphicsView *vista, Jugador *jugador, const QString &rutaFondo, const QString &rutaColision, QObject *parent)
    : QGraphicsScene(parent), v(vista), j(jugador), rf(rutaFondo), rc(rutaColision) {
    connect(&relojProximidadLocal, &QTimer::timeout,
            this, &JuegoAulaKant::actualizarProximidad);
    relojProximidadLocal.setInterval(40);

    connect(&relojAnimKant, &QTimer::timeout,
            this, &JuegoAulaKant::actualizarAnimKant);
    relojAnimKant.setInterval(350);
}

void JuegoAulaKant::cargar() {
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
        qWarning("No se pudo cargar el fondo de JuegoAulaKant");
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
    crearNPCyObjetos();
    cargarPreguntas();

    txtPrompt = addText("", fuentePixel);
    txtPrompt->setDefaultTextColor(Qt::white);
    txtPrompt->setZValue(400);
    txtPrompt->setVisible(false);

    relojProximidadLocal.start();
    relojAnimKant.start();
}

void JuegoAulaKant::prepararMascara() {
    QImage base(rc);
    if (base.isNull()) {
        qWarning("No se pudo cargar la máscara de colisión de JuegoAulaKant");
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

void JuegoAulaKant::crearPanelPregunta() {
    const qreal px = 0;
    const qreal py = 0;
    const qreal pw = 750;
    const qreal ph = 110;

    panelRect = QRectF(px, py, pw, ph);

    panel = addRect(panelRect,
                    QPen(Qt::NoPen),
                    QBrush(QColor("#c48447")));
    panel->setZValue(150);
    panel->setVisible(false);

    QFont f = fuentePixel;
    f.setPointSize(6);

    txtNombreKant = addText("Emmanuel Kant:", f);
    txtNombreKant->setDefaultTextColor(Qt::white);
    txtNombreKant->setPos(px + 8, py + 4);
    txtNombreKant->setZValue(151);
    txtNombreKant->setVisible(false);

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
        txtOpciones[i]->setPos(px + 16,
                               py + 42 + i * 16);
        txtOpciones[i]->setZValue(151);
        txtOpciones[i]->setVisible(false);
    }
}

void JuegoAulaKant::crearNPCyObjetos() {
    framesKantIdle.clear();
    QPixmap kant0(":/Images/InactivoEmmanuelKant/inactivoKant_up.png");
    QPixmap kant1(":/Images/InactivoEmmanuelKant/inactivoKant_up1.png");
    if (!kant0.isNull()) framesKantIdle.push_back(kant0);
    if (!kant1.isNull()) framesKantIdle.push_back(kant1);
    if (framesKantIdle.isEmpty()) return;

    kantItem = addPixmap(framesKantIdle[0]);
    kantItem->setZValue(50);

    const qreal offsetY = 110.0;
    const qreal alfX = 340;
    const qreal alfY = 254;
    const qreal alfW = 80;
    const qreal alfH = 70;

    QRectF rK = kantItem->boundingRect();
    qreal xK = alfX + (alfW - rK.width())  / 2.0;
    qreal yK = alfY + (alfH - rK.height()) / 2.0;
    kantItem->setPos(xK, yK);

    QPixmap pLibreria(":/Images/MiniJuegoAulaKant/Libreria.png");
    libreroIzq = addPixmap(pLibreria);
    libreroIzq->setPos(41.3, 50.0 + offsetY);
    libreroIzq->setZValue(10);

    libreroDer = addPixmap(pLibreria);
    libreroDer->setPos(612.3, 50.0 + offsetY);
    libreroDer->setZValue(10);

    QPixmap pPlanta(":/Images/MiniJuegoAulaKant/Planta.png");
    palmeraIzq = addPixmap(pPlanta);
    palmeraIzq->setPos(120.1, 73.7 + offsetY);
    palmeraIzq->setZValue(10);

    palmeraDer = addPixmap(pPlanta);
    palmeraDer->setPos(530.3, 73.7 + offsetY);
    palmeraDer->setZValue(10);

    QPixmap pLibroPura(":/Images/MiniJuegoAulaKant/LibroRazonPura.png");
    QPixmap pLibroPract(":/Images/MiniJuegoAulaKant/LibroRazonPractica.png");

    libroPura = addPixmap(pLibroPura);
    libroPura->setPos(209.8, 256.5 + offsetY);
    libroPura->setZValue(20);

    libroPractica = addPixmap(pLibroPract);
    libroPractica->setPos(481.4, 256.5 + offsetY);
    libroPractica->setZValue(20);

    QPixmap pSistema(":/Images/MiniJuegoAulaKant/SistemaSolar.png");
    QPixmap pDino(":/Images/MiniJuegoAulaKant/Prehistoria.png");

    pinturaSistema = addPixmap(pSistema);
    pinturaSistema->setPos(40.3, 374.5 + offsetY);
    pinturaSistema->setZValue(10);

    pinturaDino = addPixmap(pDino);
    pinturaDino->setPos(655.3, 374.5 + offsetY);
    pinturaDino->setZValue(10);

    objetosPista.clear();
    objetosPista.push_back({1, palmeraIzq});
    objetosPista.push_back({2, pinturaDino});
    objetosPista.push_back({3, libreroDer});
    objetosPista.push_back({4, palmeraDer});
    objetosPista.push_back({5, pinturaSistema});
    objetosPista.push_back({6, libreroIzq});
}

void JuegoAulaKant::cargarPreguntas() {
    preguntas.clear();

    PreguntaKant q1;
    q1.texto = "1. Seleccione el mandato cuya obligacion "
               "viene del miedo al castigo o la busqueda de un premio:";
    q1.opA = "Imperativo Hipotetico.";
    q1.opB = "Imperativo categorico.";
    q1.opC = "Ambos.";
    q1.opD = "Ninguno.";
    q1.letraCorrecta = "A";
    q1.indicePista = 1;
    preguntas.append(q1);

    PreguntaKant q2;
    q2.texto = "2. Para Emanuel Kant, es posible conocer lo que "
               "las cosas nos permiten a traves de nuestros sentidos:";
    q2.opA = "Conocimiento Noumenico.";
    q2.opB = "Conocimiento fenomenico.";
    q2.opC = "Conocimiento empirico.";
    q2.opD = "Conocimiento racional.";
    q2.letraCorrecta = "B";
    q2.indicePista = 2;
    preguntas.append(q2);

    PreguntaKant q3;
    q3.texto = "3. Kant decia que el lema de la ilustracion era "
               "\"Sapere aude\", que significa:";
    q3.opA = "Sopesa tus acciones.";
    q3.opB = "Atrevete a saber por ti mismo.";
    q3.opC = "Saber a la fuerza.";
    q3.opD = "Someterse al conocimiento.";
    q3.letraCorrecta = "B";
    q3.indicePista = 3;
    preguntas.append(q3);

    PreguntaKant q4;
    q4.texto = "4. Kant cambia el centro del conocimiento "
               "del objeto al sujeto, a esto se le llama:";
    q4.opA = "Subjetivismo.";
    q4.opB = "Prejuicio.";
    q4.opC = "Giro copernicano.";
    q4.opD = "Suerte.";
    q4.letraCorrecta = "C";
    q4.indicePista = 4;
    preguntas.append(q4);

    PreguntaKant q5;
    q5.texto = "5. La postura conciliadora de Kant respecto a "
               "empiristas y racionalistas se llama:";
    q5.opA = "Racionalismo.";
    q5.opB = "Empirismo.";
    q5.opC = "Criticismo.";
    q5.opD = "Escepticismo.";
    q5.letraCorrecta = "C";
    q5.indicePista = 5;
    preguntas.append(q5);

    PreguntaKant q6;
    q6.texto = "6. De las siguientes obras, seleccione aquella "
               "que define su epistemologia:";
    q6.opA = "Critica de la razon practica.";
    q6.opB = "Critica de la razon pura.";
    q6.opC = "Critica del juicio.";
    q6.opD = "Critica fenomenologica.";
    q6.letraCorrecta = "B";
    q6.indicePista = 6;
    preguntas.append(q6);

    indicePreguntaActual = 0;
    preguntaActiva = false;
    puedeResponder = false;
    pistaVista = false;
    respuestasCorrectas = 0;
    juegoTerminado = false;
}

void JuegoAulaKant::entrar(const QPointF &posJugadorPuerta) {
    if (!j) return;

    if (!items().contains(j))
        addItem(j);

    j->cambiarMascara(colision);
    j->aparecerEn(int(posJugadorPuerta.x()), int(posJugadorPuerta.y()));
    j->establecerDireccion(Direccion::Arriba);

    zonaPuertaSalida = QRectF(
        posJugadorPuerta.x() - 10, posJugadorPuerta.y() - 10, 40, 20
    );

    panelVisible = false;
    if (panel) panel->setVisible(false);
    if (txtNombreKant) txtNombreKant->setVisible(false);
    if (txtPregunta) txtPregunta->setVisible(false);
    for (int i = 0; i < 4; ++i)
        if (txtOpciones[i]) txtOpciones[i]->setVisible(false);

    indicePreguntaActual = 0;
    preguntaActiva = false;
    puedeResponder = false;
    pistaVista = false;
    respuestasCorrectas = 0;
    juegoTerminado = false;

    relojProximidadLocal.start();
    relojAnimKant.start();
}

void JuegoAulaKant::actualizarAnimKant() {
    if (!kantItem || framesKantIdle.isEmpty()) return;
    indiceFrameKant = (indiceFrameKant + 1) % framesKantIdle.size();
    kantItem->setPixmap(framesKantIdle[indiceFrameKant]);
}

bool JuegoAulaKant::jugadorCercaDeKant() const {
    if (!j || !kantItem) return false;
    QRectF rj = j->sceneBoundingRect();
    QRectF rk = kantItem->sceneBoundingRect();
    QRectF zona = rk.adjusted(-20, -10, 20, 20);
    return zona.intersects(rj);
}

QGraphicsPixmapItem *JuegoAulaKant::objetoInteractivoCercano() const {
    if (!j) return nullptr;
    QRectF rj = j->sceneBoundingRect();

    if (libroPura) {
        QRectF zona = libroPura->sceneBoundingRect().adjusted(-10,-10,10,10);
        if (zona.intersects(rj)) return libroPura;
    }
    if (libroPractica) {
        QRectF zona = libroPractica->sceneBoundingRect().adjusted(-10,-10,10,10);
        if (zona.intersects(rj)) return libroPractica;
    }

    if (preguntaActiva && !pistaVista && indicePreguntaActual < preguntas.size()) {
        int idxPista = preguntas[indicePreguntaActual].indicePista;
        for (const ObjetoPista &op : objetosPista) {
            if (op.indicePista != idxPista || !op.item) continue;
            QRectF zona = op.item->sceneBoundingRect().adjusted(-10,-10,10,10);
            if (zona.intersects(rj))
                return op.item;
        }
    }
    return nullptr;
}

void JuegoAulaKant::mostrarPrompt(const QString &texto, const QRectF &ref) {
    if (!txtPrompt) return;
    txtPrompt->setPlainText(texto);
    qreal x = ref.center().x() - txtPrompt->boundingRect().width() / 2.0;
    qreal y = ref.top() - 24;
    txtPrompt->setPos(x, y);
    txtPrompt->setVisible(true);
}

void JuegoAulaKant::ocultarPrompt() {
    if (txtPrompt) txtPrompt->setVisible(false);
}

void JuegoAulaKant::actualizarProximidad() {
    if (!j || overlayActiva) {
        ocultarPrompt();
        return;
    }

    ocultarPrompt();
    QRectF rj = j->sceneBoundingRect();

    if (juegoTerminado) {
        if (zonaPuertaSalida.intersects(rj)) {
            mostrarPrompt("[E] - SALIR", rj);
        }
        return;
    }

    if (!preguntaActiva && jugadorCercaDeKant()) {
        mostrarPrompt("[E] - HABLAR", rj);
        return;
    }

    QGraphicsPixmapItem *objCerca = objetoInteractivoCercano();
    if (objCerca) {
        mostrarPrompt("[R] - VER", rj);
    }
}

void JuegoAulaKant::mostrarPreguntaActual() {
    if (!panel || !txtPregunta) return;
    if (indicePreguntaActual < 0 || indicePreguntaActual >= preguntas.size())
        return;

    const PreguntaKant &p = preguntas[indicePreguntaActual];

    panelVisible = true;
    panel->setVisible(true);
    if (txtNombreKant) txtNombreKant->setVisible(true);
    txtPregunta->setVisible(true);
    for (int i = 0; i < 4; ++i)
        txtOpciones[i]->setVisible(true);

    txtPregunta->setPlainText(p.texto);

    txtOpciones[0]->setPlainText("A) " + p.opA);
    txtOpciones[1]->setPlainText("B) " + p.opB);
    txtOpciones[2]->setPlainText("C) " + p.opC);
    txtOpciones[3]->setPlainText("D) " + p.opD);
}

void JuegoAulaKant::procesarRespuesta(const QString &letra) {
    if (indicePreguntaActual < 0 || indicePreguntaActual >= preguntas.size())
        return;

    const PreguntaKant &p = preguntas[indicePreguntaActual];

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

    bool correcta = (letra == p.letraCorrecta);

    if (correcta)
        ++respuestasCorrectas;

    if (letra == "A") a = correcta ? verde(a) : rojo(a);
    if (letra == "B") b = correcta ? verde(b) : rojo(b);
    if (letra == "C") c = correcta ? verde(c) : rojo(c);
    if (letra == "D") d = correcta ? verde(d) : rojo(d);

    if (!correcta) {
        if (p.letraCorrecta == "A") a = verde("A) " + p.opA);
        if (p.letraCorrecta == "B") b = verde("B) " + p.opB);
        if (p.letraCorrecta == "C") c = verde("C) " + p.opC);
        if (p.letraCorrecta == "D") d = verde("D) " + p.opD);
    }

    txtOpciones[0]->setHtml(a);
    txtOpciones[1]->setHtml(b);
    txtOpciones[2]->setHtml(c);
    txtOpciones[3]->setHtml(d);

    preguntaActiva = false;
    puedeResponder = false;
    pistaVista = false;

    indicePreguntaActual++;

    if (indicePreguntaActual >= preguntas.size()) {
        juegoTerminado = true;

        for (int i = 0; i < 4; ++i) {
            if (txtOpciones[i]) {
                txtOpciones[i]->setPlainText("");
                txtOpciones[i]->setVisible(false);
            }
        }

        QString msg = QString(
                          "<b>¡HAS TERMINADO TODAS LA PREGUNTAS!</b><br><br>"
                          "<b>ACIERTOS: %1 de %2</b><br><br>"
                          "<b>VE A LA PUERTA Y PULSA E PARA SALIR</b>"
                          ).arg(respuestasCorrectas)
                          .arg(preguntas.size());

        txtPregunta->setHtml(msg);
    } else {
        txtPregunta->setHtml("<b>Busca la siguiente pista y luego vuelve a hablar conmigo.</b>");
    }
}

void JuegoAulaKant::abrirImagenModal(const QString &ruta) {
    if (overlayActiva)
        cerrarImagenModal();

    overlayRect = addRect(sceneRect(),
                          QPen(Qt::NoPen),
                          QBrush(QColor(0,0,0,180)));
    overlayRect->setZValue(500);

    QPixmap p(ruta);
    overlayImagen = addPixmap(p);
    overlayImagen->setZValue(501);

    qreal x = (sceneRect().width()  - p.width())  / 2.0;
    qreal y = (sceneRect().height() - p.height()) / 2.0;
    overlayImagen->setPos(x, y);

    overlayActiva = true;
    ocultarPrompt();
}

void JuegoAulaKant::cerrarImagenModal() {
    if (!overlayActiva) return;

    if (overlayRect) {
        removeItem(overlayRect);
        delete overlayRect;
        overlayRect = nullptr;
    }
    if (overlayImagen) {
        removeItem(overlayImagen);
        delete overlayImagen;
        overlayImagen = nullptr;
    }
    overlayActiva = false;
}

void JuegoAulaKant::keyPressEvent(QKeyEvent *event) {
    if (overlayActiva) {
        cerrarImagenModal();
        event->accept();
        return;
    }

    if (event->key() == Qt::Key_E) {
        if (!j) {
            QGraphicsScene::keyPressEvent(event);
            return;
        }

        QRectF rj = j->sceneBoundingRect();

        if (juegoTerminado) {
            if (zonaPuertaSalida.intersects(rj)) {
                emit juegoCompletado(respuestasCorrectas == preguntas.size());
                emit solicitarSalidaALobby();
                event->accept();
                return;
            }
            QGraphicsScene::keyPressEvent(event);
            return;
        }

        if (!preguntaActiva && jugadorCercaDeKant()) {
            preguntaActiva = true;
            puedeResponder = false;
            pistaVista = false;
            mostrarPreguntaActual();
            event->accept();
            return;
        }

        QGraphicsScene::keyPressEvent(event);
        return;
    }

    if (event->key() == Qt::Key_R) {
        if (!j) {
            QGraphicsScene::keyPressEvent(event);
            return;
        }

        QGraphicsPixmapItem *obj = objetoInteractivoCercano();
        if (!obj) {
            QGraphicsScene::keyPressEvent(event);
            return;
        }

        if (obj == libroPura) {
            abrirImagenModal(":/Images/MiniJuegoAulaKant/LibroAbiertoRazonPura.png");
            event->accept();
            return;
        }
        if (obj == libroPractica) {
            abrirImagenModal(":/Images/MiniJuegoAulaKant/LibroAbiertoRazonPractica.png");
            event->accept();
            return;
        }

        if (preguntaActiva && indicePreguntaActual < preguntas.size()) {
            int idxPista = preguntas[indicePreguntaActual].indicePista;

            int pistaDeEste = -1;
            for (const ObjetoPista &op : objetosPista) {
                if (op.item == obj) {
                    pistaDeEste = op.indicePista;
                    break;
                }
            }

            if (pistaDeEste == idxPista) {
                QString ruta;

                if (idxPista == 3 || idxPista == 6) {
                    ruta = ":/Images/MiniJuegoAulaKant/Respuesta3y6.png";
                } else {
                    ruta = QString(":/Images/MiniJuegoAulaKant/Respuesta%1.png")
                    .arg(idxPista);
                }

                abrirImagenModal(ruta);
                pistaVista = true;
                puedeResponder = true;
                event->accept();
                return;
            }
        }
        QGraphicsScene::keyPressEvent(event);
        return;
    }
    QGraphicsScene::keyPressEvent(event);
}

void JuegoAulaKant::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (overlayActiva) {
        cerrarImagenModal();
        event->accept();
        return;
    }

    if (panelVisible && preguntaActiva && puedeResponder) {
        QPointF p = event->scenePos();
        for (int i = 0; i < 4; ++i) {
            if (!txtOpciones[i]) continue;

            if (txtOpciones[i]->contains(txtOpciones[i]->mapFromScene(p))) {
                QString letra;
                if (i == 0) letra = "A";
                if (i == 1) letra = "B";
                if (i == 2) letra = "C";
                if (i == 3) letra = "D";

                procesarRespuesta(letra);
                event->accept();
                return;
            }
        }
    }

    QGraphicsScene::mousePressEvent(event);
}
