#include "JuegoCiencia.h"
#include "Jugador.h"
#include <QPixmap>
#include <QPen>
#include <QBrush>
#include <QFontDatabase>
#include <QKeyEvent>
#include <QTextDocument>
#include <QTextCursor>
#include <QTextBlockFormat>

JuegoCiencia::JuegoCiencia(QGraphicsView* vista, Jugador* jugador, const QString& rutaFondo, const QString& rutaColision, QObject* parent)
    : QGraphicsScene(parent), v(vista), j(jugador), rf(rutaFondo), rc(rutaColision) {
}

void JuegoCiencia::cargar() {
    cargarFuente();

    QPixmap p(rf);
    fondo = addPixmap(p);
    fondo->setZValue(0);
    setSceneRect(0,0,p.width(),p.height());
    colision = QImage(rc).convertToFormat(QImage::Format_RGBA8888);

    if (v) {
        v->setFixedSize(560, 660);
        v->setSceneRect(0,0,560,660);
        v->setAlignment(Qt::AlignLeft | Qt::AlignTop);
        v->setTransform(QTransform());
        v->setFocusPolicy(Qt::StrongFocus);
    }

    crearPanelPreguntas();
    cargarPreguntas();
    crearMesasIniciales();
    colocarOpcionesPrimera();
    mostrarPreguntaActual();
    crearPromptResponder();
    connect(&relojResponder, &QTimer::timeout,
            this, &JuegoCiencia::actualizarPromptResponder);
    relojResponder.start(40);

    txtSalir = addText("[E] - SALIR", fuentePixel);
    txtSalir->setDefaultTextColor(Qt::white);
    txtSalir->setZValue(120);
    txtSalir->setVisible(false);

    connect(&relojProximidad, &QTimer::timeout,
            this, &JuegoCiencia::actualizarProximidad);
    relojProximidad.start(40);

    setFocus();
}

void JuegoCiencia::entrar(const QPointF& pos) {
    if (v) v->setScene(this);
    if (j && !items().contains(j)) addItem(j);
    if (j) {
        j->cambiarMascara(colision);
        j->aparecerEn(int(pos.x()), int(pos.y()));

        zonaSalida = QRectF(pos.x() - 30, pos.y() - 20, 60, 40);
    }
}

void JuegoCiencia::cargarFuente()
{
    int id = QFontDatabase::addApplicationFont(":/Fonts/PressStart2P-Regular.ttf");
    if (id != -1) {
        QString family = QFontDatabase::applicationFontFamilies(id).value(0);
        fuentePixel = QFont(family, 6);
    } else {
        fuentePixel = QFont("Courier New", 6);
    }
}


void JuegoCiencia::crearPanelPreguntas() {
    panel = addRect(0, 560, 560, 100, QPen(QColor(0,0,0), 6), QBrush(QColor("#463a46")));
    panel->setZValue(50);

    fuentePixel.setPointSize(6);

    txtPregunta = addText("", fuentePixel);
    txtPregunta->setDefaultTextColor(Qt::white);
    txtPregunta->setTextWidth(540);
    txtPregunta->setPos(10, 565);
    txtPregunta->setZValue(60);

    txtOpciones = addText("", fuentePixel);
    txtOpciones->setDefaultTextColor(Qt::white);
    txtOpciones->setTextWidth(540);
    txtOpciones->setPos(10, 610);
    txtOpciones->setZValue(60);
}

void JuegoCiencia::cargarPreguntas() {
    PreguntaCiencia p1;
    p1.enunciado = "1. Entre los siguientes renacentistas seleccione, uno de los precursores filósofo-científico del heliocentrismo (teoría que afirma que el sol es el centro del universo):";
    p1.opA = "A) Tomas Moro.";
    p1.opB = "B) Galileo.";
    p1.opC = "C) Platón.";
    p1.opD = "D) Arquímedes.";
    p1.letraCorrecta = "B";
    cola.encolar(p1);

    PreguntaCiencia p2;
    p2.enunciado = "2. El método científico se introduce por el interés de tres filósofos. Entre los siguientes uno de los mencionados no es precursor del método científico:";
    p2.opA = "A) Francis Bacon.";
    p2.opB = "B) Galileo Galilei.";
    p2.opC = "C) Nicolás Maquiavelo.";
    p2.opD = "D) René Descartes.";
    p2.letraCorrecta = "C";
    cola.encolar(p2);

    PreguntaCiencia p3;
    p3.enunciado = "3. Es uno de los precursores del pensamiento Moderno:";
    p3.opA = "A) Isaac Newton.";
    p3.opB = "B) René Descartes.";
    p3.opC = "C) Erasmo de Roterdam.";
    p3.opD = "D) Francis Bacon.";
    p3.letraCorrecta = "B";
    cola.encolar(p3);

    PreguntaCiencia p4;
    p4.enunciado = "4. De los siguientes filósofos niega el geocentrismo (teoría que afirma que el centro de nuestro sistema solar es la tierra):";
    p4.opA = "A) Aristóteles.";
    p4.opB = "B) Nicolás Copérnico.";
    p4.opC = "C) Tomás de Aquino.";
    p4.opD = "D) Isaac Newton.";
    p4.letraCorrecta = "B";
    cola.encolar(p4);

    PreguntaCiencia p5;
    p5.enunciado = "5. Uno de los inventos que suscitó un conocimiento ilimitado, fue el de Gutenberg:";
    p5.opA = "A) El astrolabio.";
    p5.opB = "B) La imprenta.";
    p5.opC = "C) La Nao y la Carabela.";
    p5.opD = "D) El Telescopio.";
    p5.letraCorrecta = "B";
    cola.encolar(p5);
}

void JuegoCiencia::crearMesasIniciales() {
    QPixmap pa(":/Images/MiniJuegoCiencia/Diamante.png");
    mesaA = addPixmap(pa);
    mesaA->setOffset(-pa.width()/2.0, -pa.height()/2.0);
    mesaA->setPos(135, 300);
    mesaA->setZValue(5);

    QPixmap pb(":/Images/MiniJuegoCiencia/Obsidiana.png");
    mesaB = addPixmap(pb);
    mesaB->setOffset(-pb.width()/2.0, -pb.height()/2.0);
    mesaB->setPos(135, 430);
    mesaB->setZValue(5);

    QPixmap pc(":/Images/MiniJuegoCiencia/Oro.png");
    mesaC = addPixmap(pc);
    mesaC->setOffset(-pc.width()/2.0, -pc.height()/2.0);
    mesaC->setPos(450, 300);
    mesaC->setZValue(5);

    QPixmap pd(":/Images/MiniJuegoCiencia/Hierro.png");
    mesaD = addPixmap(pd);
    mesaD->setOffset(-pd.width()/2.0, -pd.height()/2.0);
    mesaD->setPos(450, 430);
    mesaD->setZValue(5);
}

void JuegoCiencia::mostrarPreguntaActual() {
    if (!cola.hayPregunta()) return;
    PreguntaCiencia p = cola.actual();

    if (txtPregunta) {
        QTextDocument* doc = new QTextDocument();
        doc->setDefaultFont(fuentePixel);
        doc->setTextWidth(540);

        QTextCursor cursor(doc);
        QTextBlockFormat format;
        format.setLineHeight(160, QTextBlockFormat::ProportionalHeight);
        cursor.setBlockFormat(format);

        QTextCharFormat charFormat;
        charFormat.setFont(fuentePixel);
        charFormat.setForeground(QBrush(Qt::white));

        cursor.insertText(p.enunciado, charFormat);
        txtPregunta->setDocument(doc);
    }

    if (txtOpciones) {
        QString html =
            "<table width='540' style='font-family:\"Press Start 2P\"; font-size:6pt; color:white;'>"
            "  <tr>"
            "    <td width='270'>" + p.opA + "</td>"
                      "    <td>" + p.opC + "</td>"
                      "  </tr>"
                      "  <tr>"
                      "    <td height='6'></td><td></td>"
                      "  </tr>"
                      "  <tr>"
                      "    <td>" + p.opB + "</td>"
                      "    <td>" + p.opD + "</td>"
                      "  </tr>"
                      "</table>";

        txtOpciones->setHtml(html);
    }
}

void JuegoCiencia::siguientePregunta() {
    if (!cola.hayPregunta()) return;

    int idx = cola.indiceActual();

    if (idx == 0) {
        colocarOpcionesSegunda();
    } else if (idx == 1) {
        colocarOpcionesTercera();
    } else if (idx == 2) {
        colocarOpcionesCuarta();
    } else if (idx == 3) {
        colocarOpcionesQuinta();
    }

    cola.avanzar();
    mostrarPreguntaActual();
}

void JuegoCiencia::colocarOpcionesPrimera() {
    if (!mesaA || !mesaB || !mesaC || !mesaD) return;

    mesaA->setPixmap(QPixmap(":/Images/MiniJuegoCiencia/Diamante.png"));
    mesaA->setOffset(-mesaA->pixmap().width()/2.0, -mesaA->pixmap().height()/2.0);
    mesaA->setPos(135, 300);

    mesaB->setPixmap(QPixmap(":/Images/MiniJuegoCiencia/Hierro.png"));
    mesaB->setOffset(-mesaB->pixmap().width()/2.0, -mesaB->pixmap().height()/2.0);
    mesaB->setPos(135, 430);

    mesaC->setPixmap(QPixmap(":/Images/MiniJuegoCiencia/Oro.png"));
    mesaC->setOffset(-mesaC->pixmap().width()/2.0, -mesaC->pixmap().height()/2.0);
    mesaC->setPos(450, 300);

    mesaD->setPixmap(QPixmap(":/Images/MiniJuegoCiencia/Obsidiana.png"));
    mesaD->setOffset(-mesaD->pixmap().width()/2.0, -mesaD->pixmap().height()/2.0);
    mesaD->setPos(450, 430);
}

void JuegoCiencia::colocarOpcionesSegunda() {
    if (!mesaA || !mesaB || !mesaC || !mesaD) return;

    mesaC->setPixmap(QPixmap(":/Images/MiniJuegoCiencia/DisenoDamascoHierro.png"));
    mesaC->setOffset(-mesaC->pixmap().width()/2.0, -mesaC->pixmap().height()/2.0);
    mesaC->setPos(450, 300);

    mesaB->setPixmap(QPixmap(":/Images/MiniJuegoCiencia/DisenoDamascoOro.png"));
    mesaB->setOffset(-mesaB->pixmap().width()/2.0, -mesaB->pixmap().height()/2.0);
    mesaB->setPos(135, 430);

    mesaA->setPixmap(QPixmap(":/Images/MiniJuegoCiencia/DisenoDamascoDiamante.png"));
    mesaA->setOffset(-mesaA->pixmap().width()/2.0, -mesaA->pixmap().height()/2.0);
    mesaA->setPos(135, 300);

    mesaD->setPixmap(QPixmap(":/Images/MiniJuegoCiencia/DisenoDamascoObsidiana.png"));
    mesaD->setOffset(-mesaD->pixmap().width()/2.0, -mesaD->pixmap().height()/2.0);
    mesaD->setPos(450, 430);
}

void JuegoCiencia::colocarOpcionesTercera() {
    if (!mesaA || !mesaB || !mesaC || !mesaD) return;

    mesaB->setPixmap(QPixmap(":/Images/MiniJuegoCiencia/GuardaOro.png"));
    mesaB->setOffset(-mesaB->pixmap().width()/2.0, -mesaB->pixmap().height()/2.0);
    mesaB->setPos(135, 430);

    mesaA->setPixmap(QPixmap(":/Images/MiniJuegoCiencia/GuardaDiamante.png"));
    mesaA->setOffset(-mesaA->pixmap().width()/2.0, -mesaA->pixmap().height()/2.0);
    mesaA->setPos(135, 300);

    mesaC->setPixmap(QPixmap(":/Images/MiniJuegoCiencia/GuardaObsidiana.png"));
    mesaC->setOffset(-mesaC->pixmap().width()/2.0, -mesaC->pixmap().height()/2.0);
    mesaC->setPos(450, 300);

    mesaD->setPixmap(QPixmap(":/Images/MiniJuegoCiencia/GuardaHierro.png"));
    mesaD->setOffset(-mesaD->pixmap().width()/2.0, -mesaD->pixmap().height()/2.0);
    mesaD->setPos(450, 430);
}

void JuegoCiencia::colocarOpcionesCuarta() {
    if (!mesaA || !mesaB || !mesaC || !mesaD) return;

    mesaB->setPixmap(QPixmap(":/Images/MiniJuegoCiencia/MangoCuero.png"));
    mesaB->setOffset(-mesaB->pixmap().width()/2.0, -mesaB->pixmap().height()/2.0);
    mesaB->setPos(135, 430);

    mesaA->setPixmap(QPixmap(":/Images/MiniJuegoCiencia/MangoHierro.png"));
    mesaA->setOffset(-mesaA->pixmap().width()/2.0, -mesaA->pixmap().height()/2.0);
    mesaA->setPos(135, 300);

    mesaC->setPixmap(QPixmap(":/Images/MiniJuegoCiencia/MangoMaderaClara.png"));
    mesaC->setOffset(-mesaC->pixmap().width()/2.0, -mesaC->pixmap().height()/2.0);
    mesaC->setPos(450, 300);

    mesaD->setPixmap(QPixmap(":/Images/MiniJuegoCiencia/MangoMaderaOscura.png"));
    mesaD->setOffset(-mesaD->pixmap().width()/2.0, -mesaD->pixmap().height()/2.0);
    mesaD->setPos(450, 430);
}

void JuegoCiencia::colocarOpcionesQuinta() {
    if (!mesaA || !mesaB || !mesaC || !mesaD) return;

    mesaB->setPixmap(QPixmap(":/Images/MiniJuegoCiencia/PomelOro1.png"));
    mesaB->setOffset(-mesaB->pixmap().width()/2.0, -mesaB->pixmap().height()/2.0);
    mesaB->setPos(135, 430);

    mesaA->setPixmap(QPixmap(":/Images/MiniJuegoCiencia/PomelOro2.png"));
    mesaA->setOffset(-mesaA->pixmap().width()/2.0, -mesaA->pixmap().height()/2.0);
    mesaA->setPos(135, 300);

    mesaC->setPixmap(QPixmap(":/Images/MiniJuegoCiencia/PomelObsidiana.png"));
    mesaC->setOffset(-mesaC->pixmap().width()/2.0, -mesaC->pixmap().height()/2.0);
    mesaC->setPos(450, 300);

    mesaD->setPixmap(QPixmap(":/Images/MiniJuegoCiencia/PomelHierroOro.png"));
    mesaD->setOffset(-mesaD->pixmap().width()/2.0, -mesaD->pixmap().height()/2.0);
    mesaD->setPos(450, 430);
}

QString JuegoCiencia::letraDesdeMesaCercana() const {
    if (!j) return "";

    if (mesaA && jugadorFrenteAMesa(mesaA->sceneBoundingRect()))
        return "A";
    if (mesaC && jugadorFrenteAMesa(mesaC->sceneBoundingRect()))
        return "C";
    if (mesaB && jugadorFrenteAMesa(mesaB->sceneBoundingRect()))
        return "B";
    if (mesaD && jugadorFrenteAMesa(mesaD->sceneBoundingRect()))
        return "D";

    return "";
}

bool JuegoCiencia::jugadorFrenteAMesa(const QRectF& mesaRect) const {
    if (!j) return false;
    QRectF rj = j->sceneBoundingRect();

    QRectF frente(mesaRect.center().x() - 45, mesaRect.bottom() + 2, 90, 35);

    return frente.intersects(rj);
}

void JuegoCiencia::marcarRespuesta(const QString& letraElegida, bool correcta) {
    if (!cola.hayPregunta()) return;
    PreguntaCiencia p = cola.actual();

    QString a = p.opA;
    QString b = p.opB;
    QString c = p.opC;
    QString d = p.opD;

    auto verde = [](const QString& s){ return "<span style='color:#55ff55;'>" + s + "</span>"; };
    auto rojo  = [](const QString& s){ return "<span style='color:#ff5555;'>" + s + "</span>"; };

    if (correcta) {
        if (p.letraCorrecta == "A") a = verde(a);
        if (p.letraCorrecta == "B") b = verde(b);
        if (p.letraCorrecta == "C") c = verde(c);
        if (p.letraCorrecta == "D") d = verde(d);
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

    QString html =
        "<table width='540' style='font-family:\"Press Start 2P\"; font-size:6pt; color:white;'>"
        "  <tr>"
        "    <td width='270'>" + a + "</td>"
              "    <td>" + c + "</td>"
              "  </tr>"
              "  <tr>"
              "    <td height='6'></td><td></td>"
              "  </tr>"
              "  <tr>"
              "    <td>" + b + "</td>"
              "    <td>" + d + "</td>"
              "  </tr>"
              "</table>";

    txtOpciones->setHtml(html);
}

void JuegoCiencia::colocarPiezaEspada() {
    static const char* piezas[] = {
        ":/Images/MiniJuegoCiencia/Espada_Hoja.png",
        ":/Images/MiniJuegoCiencia/Espada_HojaDiseno.png",
        ":/Images/MiniJuegoCiencia/Espada_HojaDisenoGuarda.png",
        ":/Images/MiniJuegoCiencia/Espada_HojaDisenoGuardaMango.png",
        ":/Images/MiniJuegoCiencia/Espada_HojaDisenoGuardaMangoPomel.png"
    };

    if (partesColocadas >= 5) return;

    QPixmap p(piezas[partesColocadas]);

    if (!espadaYunque) {
        espadaYunque = addPixmap(p);
        espadaYunque->setZValue(15);
    } else {
        espadaYunque->setPixmap(p);
    }

    espadaYunque->setOffset(-p.width()/2.0, -p.height()/2.0);
    espadaYunque->setPos(280, 250);

    partesColocadas++;
}

void JuegoCiencia::crearPromptResponder()
{
    QFont f = fuentePixel;
    f.setPointSize(6);

    txtResponder = addText("[R] - RESPONDER", f);
    txtResponder->setDefaultTextColor(Qt::white);
    txtResponder->setZValue(120);
    txtResponder->setVisible(false);
}

void JuegoCiencia::actualizarPromptResponder()
{
    if (!txtResponder || !j) return;

    // por defecto oculto
    txtResponder->setVisible(false);

    struct MesaInfo {
        QGraphicsPixmapItem* mesa;
        QString letra;
    } mesas[] = {
        { mesaA, "A" },
        { mesaB, "B" },
        { mesaC, "C" },
        { mesaD, "D" }
    };

    for (const auto &m : mesas) {
        if (!m.mesa) continue;
        if (!m.mesa->isVisible()) continue;

        QRectF rm = m.mesa->sceneBoundingRect();
        if (jugadorFrenteAMesa(rm)) {
            txtResponder->setPlainText(QString("[R] - RESPONDER %1").arg(m.letra));
            qreal x = rm.center().x() - txtResponder->boundingRect().width() / 2.0 - 10;
            qreal y = rm.bottom() - 65;
            txtResponder->setPos(x, y);
            txtResponder->setVisible(true);
            break;
        }
    }
}

void JuegoCiencia::limpiarMesas() {
    if (mesaA) {
        mesaA->setVisible(false);
        mesaA->setPixmap(QPixmap());
    }
    if (mesaB) {
        mesaB->setVisible(false);
        mesaB->setPixmap(QPixmap());
    }
    if (mesaC) {
        mesaC->setVisible(false);
        mesaC->setPixmap(QPixmap());
    }
    if (mesaD) {
        mesaD->setVisible(false);
        mesaD->setPixmap(QPixmap());
    }
}

void JuegoCiencia::cambiarAPregunta(int siguiente) {
    while (cola.indiceActual() < siguiente && cola.hayPregunta()) {
        cola.avanzar();
    }

    if (!cola.hayPregunta()) {
        limpiarMesas();
        return;
    }

    if (mesaA) mesaA->setVisible(true);
    if (mesaB) mesaB->setVisible(true);
    if (mesaC) mesaC->setVisible(true);
    if (mesaD) mesaD->setVisible(true);

    if (siguiente == 0) {
        colocarOpcionesPrimera();
    } else if (siguiente == 1) {
        colocarOpcionesSegunda();
    } else if (siguiente == 2) {
        colocarOpcionesTercera();
    } else if (siguiente == 3) {
        colocarOpcionesCuarta();
    } else if (siguiente == 4) {
        colocarOpcionesQuinta();
    }

    mostrarPreguntaActual();
}
void JuegoCiencia::mostrarMensajeFinalEnPanel(bool gano) {
    juegoTerminado = true;

    if (txtOpciones) {
        txtOpciones->setHtml("");
    }
    if (txtResponder) {
        txtResponder->setVisible(false);
    }

    const QString color = gano ? "#55ff55" : "#ff5555";
    const QString msg   = gano ? "¡HAS GANADO!" : "¡HAS PERDIDO!";

    if (txtPregunta) {
        QString html =
            "<div style='text-align:center; line-height:190%; color:" + color + ";'>"
            "<span style='font-size:18px;'>"
            + msg + "</span>" "</div>";

        txtPregunta->setHtml(html);

        qreal x = 10;
        qreal y = 600;
        txtPregunta->setPos(x, y);
    }
}

void JuegoCiencia::actualizarProximidad() {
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
                         rj.top() + 20);
        txtSalir->setVisible(true);
    } else {
        txtSalir->setVisible(false);
    }
}

void JuegoCiencia::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_E && juegoTerminado && j) {
        QPointF c = j->sceneBoundingRect().center();
        if (zonaSalida.contains(c)) {
            emit solicitarSalidaAPuertas();
            return;
        }
    }

    if (event->key() == Qt::Key_R) {
        if (!cola.hayPregunta()) return;
        if (juegoTerminado) return;

        QString letra = letraDesdeMesaCercana();
        if (letra.isEmpty()) return;

        PreguntaCiencia p = cola.actual();
        bool esCorrecta = (letra == p.letraCorrecta);

        marcarRespuesta(letra, esCorrecta);

        int actual = cola.indiceActual();
        int siguiente = actual + 1;

        QTimer::singleShot(2000, this, [=]() {
            limpiarMesas();

            if (esCorrecta) {
                aciertosSeguidos++;
                colocarPiezaEspada();
            } else {
                aciertosSeguidos = 0;
            }

            cambiarAPregunta(siguiente);

            if (siguiente >= 5) {
                bool gano = (aciertosSeguidos >= 5);
                mostrarMensajeFinalEnPanel(gano);
                if (gano)
                    emit cienciaCompletadaPerfecta();
            }
        });
        return;
    }
    QGraphicsScene::keyPressEvent(event);
}
