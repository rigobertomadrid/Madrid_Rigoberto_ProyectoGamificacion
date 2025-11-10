#ifndef QUICKSORT_H
#define QUICKSORT_H

#include <QVector>
#include <QString>
#include <utility>

struct JugadorPuntaje {
    QString nombre;
    int puntos;
};

void quicksort(QVector<JugadorPuntaje> &jugadores, int inicio, int fin);
int particion(QVector<JugadorPuntaje> &jugadores, int inicio, int fin);

#endif // QUICKSORT_H
