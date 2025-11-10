#include "JuegoBatallaFinal.h"
#include <QPixmap>
#include <QFontDatabase>
#include <QBrush>
#include <QPen>
#include <QGraphicsSceneMouseEvent>
#include <cmath>

JuegoBatallaFinal::JuegoBatallaFinal(QGraphicsView *vista, Jugador *jugador, const QString &rutaFondo, const QString &rutaColision, QObject *parent)
    : QGraphicsScene(parent), v(vista), j(jugador), rf(rutaFondo), rc(rutaColision) {
    connect(&relojCuentaAtras, &QTimer::timeout,
            this, &JuegoBatallaFinal::actualizarCuentaAtras);

    relojCuentaAtras.setInterval(1000);
    relojAnimEnemigo.setInterval(80);
    connect(&relojAnimEnemigo, &QTimer::timeout,
            this, &JuegoBatallaFinal::actualizarAtaqueEnemigo);

    relojEsperaJugador.setInterval(180);
    connect(&relojEsperaJugador, &QTimer::timeout,
            this, &JuegoBatallaFinal::comprobarJugadorEnAlfombra);

    relojDerrota.setInterval(150);
    connect(&relojDerrota, &QTimer::timeout,
            this, &JuegoBatallaFinal::actualizarAnimDerrota);
}

void JuegoBatallaFinal::cargar()
{
    cargarFuente();

    setSceneRect(0, 0, 750, 610);

    crearPanel();

    QPixmap pFondo(rf);
    fondo = addPixmap(pFondo);
    fondo->setZValue(0);
    fondo->setPos(0, 110);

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

    centroAlfombraEmpiristas = QPointF(260, 384);
    centroAlfombraRacionalistas = QPointF(499, 384);

    QFont f = fuentePixel;
    f.setPointSize(7);
    txtAtacar = addText("[Q] - ATACAR", f);
    txtAtacar->setDefaultTextColor(Qt::white);
    txtAtacar->setZValue(200);
    txtAtacar->setVisible(false);
    txtAtacar->setPos(10, panelRect.bottom() + 4);

    cargarPreguntas();

    indicePregunta = 0;
    preguntasRespondidas = 0;
    juegoTerminado = false;
    puedeResponder = false;
    esperandoJugadorParaPregunta = false;
    tiempoRestante = 10;
}

void JuegoBatallaFinal::cargarFuente()
{
    int id = QFontDatabase::addApplicationFont(":/Fonts/PressStart2P-Regular.ttf");
    if (id != -1) {
        QString family = QFontDatabase::applicationFontFamilies(id).value(0);
        fuentePixel = QFont(family, 6);
    } else {
        fuentePixel = QFont("Courier New", 6);
    }
}

void JuegoBatallaFinal::prepararMascara() {
    QImage base(rc);
    base = base.convertToFormat(QImage::Format_RGBA8888);

    QImage grande(750, 610, QImage::Format_RGBA8888);
    grande.fill(Qt::transparent);

    QPainter p(&grande);
    p.drawImage(0, 110, base);
    p.end();

    colision = grande;
}

void JuegoBatallaFinal::crearPanel()
{
    const qreal px = 0;
    const qreal py = 0;
    const qreal pw = 750;
    const qreal ph = 110;
    panelRect = QRectF(px, py, pw, ph);

    panel = addRect(panelRect, QPen(Qt::NoPen), QBrush(QColor("#714d3b")));
    panel->setZValue(150);

    QFont f = fuentePixel;
    f.setPointSize(6);

    txtPregunta = addText("", f);
    txtPregunta->setDefaultTextColor(Qt::white);
    txtPregunta->setTextWidth(pw - 160);
    txtPregunta->setPos(px + 8, py + 6);
    txtPregunta->setZValue(155);

    for (int i = 0; i < 4; ++i) {
        txtOpciones[i] = addText("", f);
        txtOpciones[i]->setDefaultTextColor(Qt::white);
        txtOpciones[i]->setTextWidth(pw - 160);
        txtOpciones[i]->setPos(px + 8, py + 30 + i * 16);
        txtOpciones[i]->setZValue(155);
    }

    QRectF rTimer(pw - 140, py + 8, 130, ph - 16);
    panelTimer = addRect(rTimer,
                         QPen(Qt::black),
                         QBrush(QColor("#7c2e26")));
    panelTimer->setZValue(151);

    QFont fTimer = fuentePixel;
    fTimer.setPointSize(12);
    txtTimer = addText("14", fTimer);
    txtTimer->setDefaultTextColor(Qt::white);
    txtTimer->setZValue(152);
    actualizarTextoTimer();
}

void JuegoBatallaFinal::cargarPreguntas()
{
    preguntas.clear();

    PreguntaBatallaFinal q1;
    q1.enunciado = "1. Para algunos de los siguientes filosofos, el criterio de verdad es la evidencia sensible:";
    q1.opA = "Empiristas.";
    q1.opB = "Criticistas.";
    q1.opC = "Racionalistas.";
    q1.opD = "Dogmaticos.";
    q1.letraCorrecta = "A";
    preguntas.append(q1);

    PreguntaBatallaFinal q2;
    q2.enunciado = "2. Corriente filosofica que tiende a negar la metafisica y sostiene que solo hay conocimiento de los fenomenos:";
    q2.opA = "Racionalistas.";
    q2.opB = "Empiristas.";
    q2.opC = "Escolasticos.";
    q2.opD = "Escepticos.";
    q2.letraCorrecta = "B";
    preguntas.append(q2);

    PreguntaBatallaFinal q3;
    q3.enunciado = "3. Para unos de los siguientes filosofos, la experiencia es la unica fuente del conocimiento:";
    q3.opA = "Epistemologos.";
    q3.opB = "Racionalistas.";
    q3.opC = "Empiristas.";
    q3.opD = "Escepticos.";
    q3.letraCorrecta = "C";
    preguntas.append(q3);

    PreguntaBatallaFinal q4;
    q4.enunciado = "4. Filosofos para quienes la unica fuente del conocimiento es la razon:";
    q4.opA = "Epistemologos.";
    q4.opB = "Racionalistas.";
    q4.opC = "Empiristas.";
    q4.opD = "Escepticos.";
    q4.letraCorrecta = "B";
    preguntas.append(q4);

    PreguntaBatallaFinal q5;
    q5.enunciado = "5. Filosofos que postulan las ideas innatas en el sujeto:";
    q5.opA = "Empiristas.";
    q5.opB = "Idealistas.";
    q5.opC = "Racionalistas.";
    q5.opD = "Innatistas.";
    q5.letraCorrecta = "C";
    preguntas.append(q5);

    PreguntaBatallaFinal q6;
    q6.enunciado = "6. Seleccione el filosofo que NO se considera racionalista:";
    q6.opA = "David Hume.";
    q6.opB = "John Locke.";
    q6.opC = "Nicolas Malebranch.";
    q6.opD = "Francis Bacon.";
    q6.letraCorrecta = "C";
    preguntas.append(q6);

    PreguntaBatallaFinal q7;
    q7.enunciado = "7. Doctrina que establece que todos nuestros conocimientos provienen de la razon:";
    q7.opA = "Empirismo.";
    q7.opB = "Criticismo.";
    q7.opC = "Racionalismo.";
    q7.opD = "Epistemologia.";
    q7.letraCorrecta = "C";
    preguntas.append(q7);

    PreguntaBatallaFinal q8;
    q8.enunciado = "8. Uno de los siguientes filosofos postula las ideas innatas en el sujeto:";
    q8.opA = "George Berkeley.";
    q8.opB = "David Hume.";
    q8.opC = "Leibniz.";
    q8.opD = "Hipatia.";
    q8.letraCorrecta = "C";
    preguntas.append(q8);
}

void JuegoBatallaFinal::mostrarPreguntaActual()
{
    if (indicePregunta < 0 || indicePregunta >= preguntas.size())
        return;

    const PreguntaBatallaFinal &p = preguntas[indicePregunta];

    txtPregunta->setPlainText(p.enunciado);
    txtOpciones[0]->setHtml("A) " + p.opA);
    txtOpciones[1]->setHtml("B) " + p.opB);
    txtOpciones[2]->setHtml("C) " + p.opC);
    txtOpciones[3]->setHtml("D) " + p.opD);

    tiempoRestante = 10;
    actualizarTextoTimer();

    if (puedeResponder) {
        relojCuentaAtras.start();
    }
}

void JuegoBatallaFinal::actualizarTextoTimer()
{
    if (!txtTimer || !panelTimer) return;

    txtTimer->setPlainText(QString::number(tiempoRestante));

    QRectF r = panelTimer->rect();
    QRectF b = txtTimer->boundingRect();
    qreal x = r.left() + (r.width()  - b.width())  / 2.0;
    qreal y = r.top()  + (r.height() - b.height()) / 2.0;
    txtTimer->setPos(x, y);
}

void JuegoBatallaFinal::entrar(const QPointF &posJugadorPuerta, int vidasJugadorInicial) {
    if (v) v->setScene(this);

    if (j) {
        if (!items().contains(j))
            addItem(j);

        j->cambiarMascara(colision);
        j->setModoBatallaFinal(true);
        j->habilitarHacha(true);

        j->aparecerEn(int(posJugadorPuerta.x()), int(posJugadorPuerta.y()));
        j->establecerDireccion(Direccion::Arriba);

        bandoJugadorAlEntrar = j->bando();
    }

    if (enemigoBatalla) {
        removeItem(enemigoBatalla);
        delete enemigoBatalla;
        enemigoBatalla = nullptr;
    }
    for (auto *c : corazonesEmpiristas) removeItem(c), delete c;
    for (auto *c : corazonesRacionalistas) removeItem(c), delete c;
    corazonesEmpiristas.clear();
    corazonesRacionalistas.clear();

    prepararSpritesEnemigoYCorazones(vidasJugadorInicial);

    indicePregunta = 0;
    preguntasRespondidas = 0;
    juegoTerminado = false;
    puedeResponder = false;
    esperandoJugadorParaPregunta = false;
    tiempoRestante = 10;
    puedeAtacarJugador = false;
    if (txtAtacar) txtAtacar->setVisible(false);

    mostrarPreguntaActual();

    esperandoJugadorParaPregunta = true;
    relojEsperaJugador.start();
}

void JuegoBatallaFinal::prepararSpritesEnemigoYCorazones(int vidasJugadorInicial) {
    bool esEmp = jugadorEsEmpirista();

    // Vidas iniciales
    vidasEmpiristas    = 4;
    vidasRacionalistas = 4;
    int vj = std::max(0, std::min(4, vidasJugadorInicial));
    if (esEmp)
        vidasEmpiristas = vj;
    else
        vidasRacionalistas = vj;

    QString rutaQuieto;
    QString baseWalkIda;
    QString baseWalkVuelta;
    QString baseAttack;

    if (esEmp) {
        rutaQuieto = ":/Images/WalkArmaEnemigoRacionalista/walkArmaEnemigoRacionalista_left.png";
        baseWalkIda = ":/Images/WalkArmaEnemigoRacionalista/walkArmaEnemigoRacionalista_left";
        baseWalkVuelta = ":/Images/WalkArmaEnemigoRacionalista/walkArmaEnemigoRacionalista_right";
        baseAttack = ":/Images/AttackEnemigoRacionalista/attackEnemigoRacionalista_left";
        posInicialEnemigo = QPointF(centroAlfombraRacionalistas.x() - 16,
                                    centroAlfombraRacionalistas.y() - 32);
    } else {
        rutaQuieto = ":/Images/WalkArmaEnemigoEmpirista/walkArmaEnemigoEmpirista_right.png";
        baseWalkIda = ":/Images/WalkArmaEnemigoEmpirista/walkArmaEnemigoEmpirista_right";
        baseWalkVuelta = ":/Images/WalkArmaEnemigoEmpirista/walkArmaEnemigoEmpirista_left";
        baseAttack = ":/Images/AttackEnemigoEmpirista/attackEnemigoEmpirista_right";
        posInicialEnemigo = QPointF(centroAlfombraEmpiristas.x() - 16,
                                    centroAlfombraEmpiristas.y() - 32);
    }
    frameQuietoEnemigo = QPixmap(rutaQuieto);

    enemigoBatalla = addPixmap(frameQuietoEnemigo);
    enemigoBatalla->setZValue(10);
    enemigoBatalla->setPos(posInicialEnemigo);

    auto cargar9 = [](const QString &base)->QVector<QPixmap>{
        QVector<QPixmap> v;
        QPixmap p0(base + ".png");
        if (!p0.isNull()) v.push_back(p0);
        for (int i = 1; i <= 8; ++i) {
            QPixmap px(base + QString::number(i) + ".png");
            if (!px.isNull()) v.push_back(px);
        }
        return v;
    };

    framesCaminarEnemigoIda = cargar9(baseWalkIda);
    framesCaminarEnemigoVuelta = cargar9(baseWalkVuelta);

    framesAtaqueEnemigo.clear();
    QPixmap p0(baseAttack + ".png");
    if (!p0.isNull()) framesAtaqueEnemigo.push_back(p0);
    for (int i = 1; i <= 5; ++i) {
        QPixmap px(baseAttack + QString::number(i) + ".png");
        if (!px.isNull()) framesAtaqueEnemigo.push_back(px);
    }

    enemigoCaminando = false;
    enemigoAtacando  = false;
    enemigoHaciaJugador = true;
    indiceFrameCaminarEnemigo = 0;
    indiceFrameAtaqueEnemigo  = 0;

    QPixmap heartLleno(":/Images/CorazonLleno.png");
    QPixmap heartVacio(":/Images/CorazonVacio.png");

    const int sep = 4;
    const int w = 24;
    qreal yBase = panelRect.bottom() + 8;

    qreal xEmp = 20;
    for (int i = 0; i < 4; ++i) {
        QGraphicsPixmapItem *h = addPixmap(
            (i < vidasEmpiristas ? heartLleno : heartVacio)
                .scaled(w, w, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        h->setZValue(200);
        h->setPos(xEmp + i * (w + sep), yBase);
        corazonesEmpiristas.append(h);
    }

    qreal xRacBase = 750 - 20 - (4 * w + 3 * sep);
    for (int i = 0; i < 4; ++i) {
        QGraphicsPixmapItem *h = addPixmap(
            (i < vidasRacionalistas ? heartLleno : heartVacio)
                .scaled(w, w, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        h->setZValue(200);
        h->setPos(xRacBase + i * (w + sep), yBase);
        corazonesRacionalistas.append(h);
    }
}

void JuegoBatallaFinal::procesarRespuesta(const QString &letraElegida) {
    if (indicePregunta < 0 || indicePregunta >= preguntas.size())
        return;

    puedeResponder = false;
    relojCuentaAtras.stop();

    const PreguntaBatallaFinal &p = preguntas[indicePregunta];

    auto verde = [](const QString &s){
        return "<span style='color:#55ff55;'>" + s + "</span>";
    };
    auto rojo  = [](const QString &s){
        return "<span style='color:#ff5555;'>" + s + "</span>";
    };

    QString a = "A) " + p.opA;
    QString b = "B) " + p.opB;
    QString c = "C) " + p.opC;
    QString d = "D) " + p.opD;

    bool correcta = false;

    if (letraElegida.isEmpty()) {
        if (p.letraCorrecta == "A") a = verde(a);
        if (p.letraCorrecta == "B") b = verde(b);
        if (p.letraCorrecta == "C") c = verde(c);
        if (p.letraCorrecta == "D") d = verde(d);

        iniciarAtaqueEnemigo();
    } else {
        correcta = (letraElegida == p.letraCorrecta);

        if (correcta) {
            if (letraElegida == "A") a = verde(a);
            if (letraElegida == "B") b = verde(b);
            if (letraElegida == "C") c = verde(c);
            if (letraElegida == "D") d = verde(d);

            puedeAtacarJugador = true;
            if (txtAtacar) {
                txtAtacar->setVisible(true);
                txtAtacar->setPos(panelRect.x() + 10, panelRect.bottom() + 4);
            }
        } else {
            if (letraElegida == "A") a = rojo(a);
            if (letraElegida == "B") b = rojo(b);
            if (letraElegida == "C") c = rojo(c);
            if (letraElegida == "D") d = rojo(d);

            if (p.letraCorrecta == "A") a = verde("A) " + p.opA);
            if (p.letraCorrecta == "B") b = verde("B) " + p.opB);
            if (p.letraCorrecta == "C") c = verde("C) " + p.opC);
            if (p.letraCorrecta == "D") d = verde("D) " + p.opD);

            iniciarAtaqueEnemigo();
        }
    }

    txtOpciones[0]->setHtml(a);
    txtOpciones[1]->setHtml(b);
    txtOpciones[2]->setHtml(c);
    txtOpciones[3]->setHtml(d);

    preguntasRespondidas++;
    indicePregunta++;
}

void JuegoBatallaFinal::mostrarMensajeFinalEnPanel(bool gano) {
    const QString color = gano ? "#55ff55" : "#ff5555";
    const QString msg = gano
                            ? "<b>¡HAS GANADO LA BATALLA FINAL!</b>"
                            : "<b>HAS PERDIDO LA BATALLA FINAL</b>";

    QString html =
        "<div style='text-align:center; line-height:190%; color:" + color + ";'>"
        "<span style='font-size:16px;'>" + msg + "</span></div>";

    txtPregunta->setHtml(html);
    txtPregunta->setTextWidth(panelRect.width() - 24);

    for (int i = 0; i < 4; ++i)
        if (txtOpciones[i]) txtOpciones[i]->setVisible(false);

    tiempoRestante = 0;
    actualizarTextoTimer();

    if (txtAtacar) txtAtacar->setVisible(false);
}

void JuegoBatallaFinal::actualizarCuentaAtras() {
    tiempoRestante--;
    actualizarTextoTimer();

    if (tiempoRestante <= 0) {
        relojCuentaAtras.stop();
        procesarRespuesta(QString());
        emit tiempoAgotado();
    }
}

void JuegoBatallaFinal::iniciarAtaqueEnemigo() {
    if (!enemigoBatalla || juegoTerminado) return;

    enemigoCaminando = true;
    enemigoAtacando  = false;
    enemigoHaciaJugador = true;
    indiceFrameCaminarEnemigo = 0;
    indiceFrameAtaqueEnemigo = 0;

    relojAnimEnemigo.start();
}

void JuegoBatallaFinal::actualizarAtaqueEnemigo() {
    if (!enemigoBatalla || !j || juegoTerminado) return;
    QPointF posE = enemigoBatalla->pos();
    if (enemigoCaminando && !enemigoAtacando) {

        QPointF objetivo;

        if (enemigoHaciaJugador) {
            QRectF rectE = enemigoBatalla->boundingRect();
            qreal anchoE = rectE.width();

            qreal xJugadorCentro = j->sceneBoundingRect().center().x();
            qreal xObjetivo      = xJugadorCentro - anchoE / 2.0;

            objetivo = QPointF(xObjetivo, posInicialEnemigo.y());
        } else {
            objetivo = posInicialEnemigo;
        }

        qreal distX = objetivo.x() - posE.x();

        if (std::abs(distX) <= velocidadEnemigo) {
            posE.setX(objetivo.x());
            enemigoBatalla->setPos(posE);

            enemigoCaminando = false;

            if (enemigoHaciaJugador) {
                enemigoAtacando = true;
                indiceFrameAtaqueEnemigo = 0;
            } else {
                if (!frameQuietoEnemigo.isNull())
                    enemigoBatalla->setPixmap(frameQuietoEnemigo);

                relojAnimEnemigo.stop();
                finalizarAtaqueEnemigo();
            }
            return;
        }

        qreal dirX = (distX > 0 ? 1.0 : -1.0);
        posE.rx() += dirX * velocidadEnemigo;
        enemigoBatalla->setPos(posE);

        const QVector<QPixmap> &frames =
            enemigoHaciaJugador ? framesCaminarEnemigoIda
                                : framesCaminarEnemigoVuelta;

        if (!frames.isEmpty()) {
            enemigoBatalla->setPixmap(frames[indiceFrameCaminarEnemigo]);
            indiceFrameCaminarEnemigo =
                (indiceFrameCaminarEnemigo + 1) % frames.size();
        }
        return;
    }

    if (enemigoAtacando) {
        if (!framesAtaqueEnemigo.isEmpty() &&
            indiceFrameAtaqueEnemigo < framesAtaqueEnemigo.size()) {

            enemigoBatalla->setPixmap(framesAtaqueEnemigo[indiceFrameAtaqueEnemigo]);

            if (indiceFrameAtaqueEnemigo == 3) {
                if (jugadorEsEmpirista())
                    quitarVidaEmpiristas();
                else
                    quitarVidaRacionalistas();

                emit jugadorPerdioVida();
            }

            indiceFrameAtaqueEnemigo++;
            return;
        }

        enemigoAtacando = false;
        enemigoCaminando  = true;
        enemigoHaciaJugador = false;
        indiceFrameCaminarEnemigo = 0;
        return;
    }
}

void JuegoBatallaFinal::finalizarAtaqueEnemigo() {
    if (juegoTerminado) return;

    enemigoCaminando = false;
    enemigoAtacando  = false;
    enemigoHaciaJugador = true;

    if (indicePregunta < preguntas.size()) {
        puedeResponder = true;
        tiempoRestante = 10;
        mostrarPreguntaActual();
        relojCuentaAtras.start();
    } else {
        bool gano = jugadorEsEmpirista()
                        ? (vidasEmpiristas >= vidasRacionalistas)
                        : (vidasRacionalistas >= vidasEmpiristas);
        terminarBatalla(gano);
    }
}

void JuegoBatallaFinal::jugadorAtacaEnemigo() {
    if (juegoTerminado) return;

    if (jugadorEsEmpirista())
        quitarVidaRacionalistas();
    else
        quitarVidaEmpiristas();

    if (juegoTerminado) return;

    esperandoJugadorParaPregunta = true;
    relojEsperaJugador.start();
}

bool JuegoBatallaFinal::jugadorEsEmpirista() const {
    return bandoJugadorAlEntrar == BandoJugador::Empirista;
}

void JuegoBatallaFinal::quitarVidaEmpiristas() {
    if (vidasEmpiristas <= 0) return;
    vidasEmpiristas--;

    if (vidasEmpiristas >= 0 && vidasEmpiristas < corazonesEmpiristas.size()) {
        QPixmap vacio(":/Images/CorazonVacio.png");
        corazonesEmpiristas[vidasEmpiristas]->setPixmap(
            vacio.scaled(24,24,Qt::KeepAspectRatio,Qt::SmoothTransformation));
    }

    if (vidasEmpiristas <= 0) {
        bool ganoJugador = !jugadorEsEmpirista();
        terminarBatalla(ganoJugador);
    }
}

void JuegoBatallaFinal::quitarVidaRacionalistas() {
    if (vidasRacionalistas <= 0) return;
    vidasRacionalistas--;

    if (vidasRacionalistas >= 0 && vidasRacionalistas < corazonesRacionalistas.size()) {
        QPixmap vacio(":/Images/CorazonVacio.png");
        corazonesRacionalistas[vidasRacionalistas]->setPixmap(
            vacio.scaled(24,24,Qt::KeepAspectRatio,Qt::SmoothTransformation));
    }

    if (vidasRacionalistas <= 0) {
        bool ganoJugador = jugadorEsEmpirista();
        terminarBatalla(ganoJugador);
    }
}

void JuegoBatallaFinal::terminarBatalla(bool ganoJugador) {
    if (juegoTerminado) return;
    juegoTerminado = true;

    resultadoFinalGanoJugador = ganoJugador;

    relojCuentaAtras.stop();
    relojAnimEnemigo.stop();
    relojEsperaJugador.stop();

    iniciarSecuenciaDerrota(ganoJugador);
}

void JuegoBatallaFinal::comprobarJugadorEnAlfombra() {
    if (!j || juegoTerminado || !esperandoJugadorParaPregunta)
        return;

    QPointF centroJ = j->sceneBoundingRect().center();
    QPointF objetivo = jugadorEsEmpirista()
                           ? centroAlfombraEmpiristas
                           : centroAlfombraRacionalistas;

    qreal dist = QLineF(centroJ, objetivo).length();

    const qreal radioAlfombra = 70.0;

    if (dist < radioAlfombra && !enemigoCaminando && !enemigoAtacando) {
        relojEsperaJugador.stop();
        esperandoJugadorParaPregunta = false;

        if (indicePregunta < preguntas.size()) {
            puedeResponder = true;
            mostrarPreguntaActual();
            relojCuentaAtras.start();
        } else if (!juegoTerminado) {
            bool gano = jugadorEsEmpirista()
            ? (vidasEmpiristas >= vidasRacionalistas)
            : (vidasRacionalistas >= vidasEmpiristas);
            terminarBatalla(gano);
        }
    }
}

void JuegoBatallaFinal::cargarAnimacionDerrota(bool ganoJugador) {
    framesDerrota.clear();

    if (spriteDerrota) {
        removeItem(spriteDerrota);
        delete spriteDerrota;
        spriteDerrota = nullptr;
    }

    bool pierdeJugador = !ganoJugador;

    QString base;
    QPointF posSprite;

    if (pierdeJugador && j) {
        if (bandoJugadorAlEntrar == BandoJugador::Empirista)
            base = ":/Images/Derrota/derrotaPersonajeEmpirista";
        else
            base = ":/Images/Derrota/derrotaPersonajeRacionalista";

        posSprite = j->pos();
        j->setVisible(false);
    } else if (enemigoBatalla) {
        if (jugadorEsEmpirista())
            base = ":/Images/Derrota/derrotaEnemigoRacionalista";
        else
            base = ":/Images/Derrota/derrotaEnemigoEmpirista";

        posSprite = enemigoBatalla->pos();
        enemigoBatalla->setVisible(false);
    } else {
        return;
    }

    QPixmap p0(base + ".png");
    if (!p0.isNull()) framesDerrota.push_back(p0);
    for (int i = 1; i <= 5; ++i) {
        QPixmap px(base + QString::number(i) + ".png");
        if (!px.isNull())
            framesDerrota.push_back(px);
    }

    if (framesDerrota.isEmpty())
        return;

    spriteDerrota = addPixmap(framesDerrota[0]);
    spriteDerrota->setZValue(20);
    spriteDerrota->setPos(posSprite);

    indiceFrameDerrota = 0;
}

void JuegoBatallaFinal::iniciarSecuenciaDerrota(bool ganoJugador) {
    mostrarMensajeFinalEnPanel(ganoJugador);

    cargarAnimacionDerrota(ganoJugador);

    if (!framesDerrota.isEmpty())
        relojDerrota.start();

    if (!playerVictoria) {
        playerVictoria = new QMediaPlayer(this);
        audioVictoria  = new QAudioOutput(this);
        playerVictoria->setAudioOutput(audioVictoria);

        audioVictoria->setVolume(1.0);
    }

    bool ganadorEmpirista;
    if (jugadorEsEmpirista()) {
        ganadorEmpirista = ganoJugador;
    } else {
        ganadorEmpirista = !ganoJugador;
    }

    if (ganadorEmpirista) {
        playerVictoria->setSource(QUrl("qrc:/Audio/IronMaidenEmpirista.mp3"));
    } else {
        playerVictoria->setSource(QUrl("qrc:/Audio/OhFortunaCarminaRacionalista.mp3"));
    }

    playerVictoria->play();

    QTimer::singleShot(15000, this, [this]() {
        if (playerVictoria)
            playerVictoria->stop();

        relojDerrota.stop();

        if (spriteDerrota && !framesDerrota.isEmpty())
            spriteDerrota->setPixmap(framesDerrota.last());

        if (j) j->setVisible(true);
        if (enemigoBatalla) enemigoBatalla->setVisible(true);

        emit batallaTerminada(resultadoFinalGanoJugador);
    });
}

void JuegoBatallaFinal::actualizarAnimDerrota() {
    if (!spriteDerrota || framesDerrota.isEmpty())
        return;

    if (indiceFrameDerrota + 1 < framesDerrota.size()) {
        indiceFrameDerrota++;
        spriteDerrota->setPixmap(framesDerrota[indiceFrameDerrota]);
    } else {
        relojDerrota.stop();
    }
}

void JuegoBatallaFinal::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    if (!puedeResponder || juegoTerminado) {
        QGraphicsScene::mousePressEvent(event);
        return;
    }

    QPointF p = event->scenePos();
    QGraphicsItem *it = itemAt(p, QTransform());
    for (int i = 0; i < 4; ++i) {
        if (!txtOpciones[i]) continue;

        if (it == txtOpciones[i] ||
            txtOpciones[i]->contains(txtOpciones[i]->mapFromScene(p))) {

            QString letra;
            if (i == 0) letra = "A";
            if (i == 1) letra = "B";
            if (i == 2) letra = "C";
            if (i == 3) letra = "D";

            procesarRespuesta(letra);
            return;
        }
    }

    QGraphicsScene::mousePressEvent(event);
}

void JuegoBatallaFinal::keyPressEvent(QKeyEvent *event) {
    if (juegoTerminado) {
        QGraphicsScene::keyPressEvent(event);
        return;
    }

    if (event->key() == Qt::Key_Q && j && puedeAtacarJugador && enemigoBatalla) {
        QRectF rj = j->sceneBoundingRect();
        QRectF re = enemigoBatalla->sceneBoundingRect();
        QRectF zonaGolpe = re.adjusted(-20, -20, 20, 20);

        if (!rj.intersects(zonaGolpe))
            return;

        puedeAtacarJugador = false;
        if (txtAtacar) txtAtacar->setVisible(false);

        j->reproducirAtaqueHacha();

        QTimer::singleShot(400, this, [this]() {
            jugadorAtacaEnemigo();
        });
        return;
    }

    QGraphicsScene::keyPressEvent(event);
}
