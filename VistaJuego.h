#ifndef VISTAJUEGO_H
#define VISTAJUEGO_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QGraphicsTextItem>
#include <QRandomGenerator>
#include <cmath>
#include <QSet>
#include <QLabel>
#include <QTimer>
#include <QImage>
#include <QWheelEvent>
#include "Jugador.h"
#include "JuegoCiencia.h"
#include "JuegoPolitica.h"
#include "JuegoArte.h"
#include "JuegoHistoria.h"
#include "JuegoCambioBandos.h"
#include "JuegoBatallaFinal.h"
#include "JuegoAulaKant.h"
#include "JuegoLabRene.h"
#include "NivelVideo.h"
#include "VentanaLogros.h"
#include "GestorLogros.h"

enum class Categoria { Arte = 0, Politica = 1, Historia = 2, Ciencia = 3 };

class JuegoCiencia;
class JuegoPolitica;
class JuegoArte;
class JuegoHistoria;
class JuegoCambioBandos;
class JuegoBatallaFinal;
class JuegoAulaKant;
class JuegoLabRene;
class GestorLogros;

class VistaJuego : public QGraphicsView {
    Q_OBJECT
public:
    explicit VistaJuego(QWidget *parent = nullptr);
    GestorLogros* getGestorLogros() const {
        return gestorLogros;
    }

    void setNombreUsuario(const QString &nombre) {
        nombreUsuario = nombre;
        if (gestorLogros)
            delete gestorLogros;
        gestorLogros = new GestorLogros(nombreUsuario, this);
    }


protected:
    void keyPressEvent(QKeyEvent *e) override;
    void keyReleaseEvent(QKeyEvent *e) override;
    void wheelEvent(QWheelEvent *e) override;

signals:
    void salirAlMenuPrincipal();

private slots:
    void onCompletadaPerfecta();

private:
    void configurarEscena();
    void cargarRecursos();
    void crearJugador();
    void posicionarJugadorInicio();
    void crearHUD();
    void mostrarHUDCorazones(bool visible);
    void crearPrompt();
    void aplicarFondo(const QString &ruta);
    void aplicarMascara(const QString &ruta);
    void actualizarProximidad();
    void setNivel(const QString &nombre);

    void abrirInteriorNivel2();
    void crearCandadosInterior();
    void mostrarCandadosInterior(bool visible);
    void crearRuleta();
    void mostrarRuleta(bool visible);
    void crearPinRuleta();

    void iniciarGiroRuleta();
    void actualizarGiroRuleta();
    void recalcularEstadoJuegos();

    QGraphicsScene escena;
    QImage mascaraColisiones;

    Jugador *jugador = nullptr;
    QSet<int> teclas;
    QVector<QLabel*> corazones;

    QGraphicsTextItem *txtInteraccion = nullptr;
    QTimer relojProximidad;

    QString nivelActual = "lobby";
    QRect puertaNivel2;

    QGraphicsPixmapItem *fondoItem = nullptr;
    QGraphicsPixmapItem *candadoArte = nullptr;
    QGraphicsPixmapItem *candadoPolitica = nullptr;
    QGraphicsPixmapItem *candadoHistoria = nullptr;
    QGraphicsPixmapItem *candadoCiencia = nullptr;
    QGraphicsPixmapItem *ruletaItem = nullptr;
    QGraphicsPixmapItem *pinRuleta = nullptr;

    QGraphicsLineItem* tachonCat[4] = {nullptr, nullptr, nullptr, nullptr};
    QSet<int> categoriasDesbloqueadas;

    Categoria detectarCategoria() const;
    void tacharCategoria(Categoria cat);
    void desbloquearCategoria(Categoria cat);

    QRectF areaRuleta;
    QTimer relojRuleta;
    bool ruletaGirando = false;
    qreal anguloRuleta = 0.0;
    qreal velocidadRuleta = 0.0;

    qreal anguloPinEscena = 0.0;
    qreal ruletaRadio = 0.0;

    JuegoCiencia* juegoCiencia = nullptr;
    QRect puertaCiencia;
    bool cienciaAbierta = false;
    bool cienciaYaJugado = false;

    int vidasActuales = 0;

    JuegoPolitica *juegoPolitica = nullptr;
    QRect puertaPolitica;
    bool politicaAbierta = false;
    bool politicaYaJugado = false;

    JuegoArte *juegoArte = nullptr;
    QRect puertaArte;
    bool arteAbierta = false;
    bool arteYaJugado = false;

    JuegoHistoria *juegoHistoria = nullptr;
    QRect puertaHistoria;
    bool historiaAbierta = false;
    bool historiaYaJugado = false;

    QRect puertaSalidaInterior;

    QRect puertaCambioBandos;
    JuegoCambioBandos *juegoCambioBandos = nullptr;

    QRect puertaBatallaFinal;
    JuegoBatallaFinal *juegoBatallaFinal = nullptr;

    QRect puertaAulaKant;
    JuegoAulaKant *juegoAulaKant = nullptr;
    bool aulaKantYaJugado = false;

    QRect puertaLabRene;
    JuegoLabRene *juegoLabRene = nullptr;
    bool labReneYaJugado = false;

    NivelVideo *nivelVideo = nullptr;
    QRect puertaNivel1;

    QRect puertaSalidaFinal;
    bool todosLosJuegosCompletados = false;

    QString nombreUsuario;
    GestorLogros *gestorLogros = nullptr;
};

#endif

