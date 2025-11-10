#ifndef GESTORLOGROS_H
#define GESTORLOGROS_H

#include <QObject>
#include <QString>
#include <QVector>
#include <QFile>
#include <QDataStream>

struct Logro {
    QString nombre;
    QString descripcion;
    bool completado;
    int puntos;
};

class GestorLogros : public QObject {
    Q_OBJECT
public:
    explicit GestorLogros(const QString &nombreUsuario, QObject *parent = nullptr);

    void marcarLogroCompletado(const QString &nombreLogro);
    QVector<Logro> obtenerLista() const;
    int obtenerPuntajeTotal() const;
    QString getUsuario() const;

private:
    QString rutaArchivo;
    QString usuario;
    QVector<Logro> logros;

    void cargar();
    void guardar();
    void inicializarLogros();
};

#endif // GESTORLOGROS_H
