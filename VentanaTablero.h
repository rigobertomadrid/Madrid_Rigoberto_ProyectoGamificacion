#ifndef VENTANATABLERO_H
#define VENTANATABLERO_H

#include <QDialog>
#include <QTableWidget>
#include <QLabel>
#include <QPushButton>
#include <QVector>

#include "QuickSort.h"

class GestorUsuarios;

class VentanaTablero : public QDialog {
    Q_OBJECT
public:
    explicit VentanaTablero(GestorUsuarios *gestor, QWidget *parent = nullptr);

private:
    // gestor con todos los usuarios (ya sabe leer DatosJuego/usuarios.dat)
    GestorUsuarios *gestorUsuarios = nullptr;

    QLabel       *lblTitulo = nullptr;
    QTableWidget *tabla     = nullptr;
    QPushButton  *btnVolver = nullptr;

    QVector<JugadorPuntaje> jugadores;

    void configurarInterfaz();
    void cargarDatos();                     // llena QVector<JugadorPuntaje> jugadores
    int  cargarPuntosUsuario(const QString &nombreUsuario); // suma puntos desde logros
    void llenarTabla();
};

#endif // VENTANATABLERO_H
