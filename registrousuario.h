#ifndef REGISTROUSUARIO_H
#define REGISTROUSUARIO_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include "GestorUsuarios.h"

class RegistroUsuario : public QDialog {
    Q_OBJECT
public:
    explicit RegistroUsuario(GestorUsuarios *gestor, QWidget *parent = nullptr);

signals:
    void usuarioCreado(const QString &nombre);

private slots:
    void intentarRegistro();

private:
    QLineEdit *entradaNombre;
    QPushButton *btnRegistrar;
    QPushButton *btnVolver;
    GestorUsuarios *gestor;
    void aplicarEstiloVentana();
};

#endif // REGISTROUSUARIO_H
