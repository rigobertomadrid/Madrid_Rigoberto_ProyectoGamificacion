#ifndef VENTANALOGROS_H
#define VENTANALOGROS_H

#include <QDialog>
#include <QTableWidget>
#include <QLabel>
#include <QPushButton>
#include "GestorLogros.h"

class VentanaLogros : public QDialog {
    Q_OBJECT
public:
    explicit VentanaLogros(GestorLogros *gestor, QWidget *parent = nullptr);

private:
    GestorLogros *gestorLogros;
    QTableWidget *tabla;
    QLabel *lblUsuario;
    QLabel *lblPuntos;
    QLabel *lblTitulo;
    QPushButton *btnCerrar;

    void configurarInterfaz();
    void llenarTabla();
};

#endif // VENTANALOGROS_H
