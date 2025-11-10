#ifndef LOGINUSUARIO_H
#define LOGINUSUARIO_H

#include <QDialog>
#include <QComboBox>
#include <QPushButton>
#include "GestorUsuarios.h"

class LoginUsuario : public QDialog {
    Q_OBJECT
public:
    explicit LoginUsuario(GestorUsuarios *gestor, QWidget *parent = nullptr);

signals:
    void usuarioSeleccionado(const QString &nombre);

private slots:
    void intentarLogin();

private:
    QComboBox *comboUsuarios;
    QPushButton *btnEntrar;
    QPushButton *btnVolver;
    GestorUsuarios *gestor;
    void aplicarEstiloVentana();
};

#endif // LOGINUSUARIO_H
