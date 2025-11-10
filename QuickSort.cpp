#include "QuickSort.h"

void quicksort(QVector<JugadorPuntaje> &jugadores, int inicio, int fin) {
    if (inicio < fin) {
        int p = particion(jugadores, inicio, fin);
        quicksort(jugadores, inicio, p - 1);
        quicksort(jugadores, p + 1, fin);
    }
}

int particion(QVector<JugadorPuntaje> &jugadores, int inicio, int fin) {
    int pivote = jugadores[fin].puntos;
    int i = inicio - 1;

    for (int j = inicio; j < fin; ++j) {
        if (jugadores[j].puntos > pivote) {
            ++i;
            std::swap(jugadores[i], jugadores[j]);
        }
    }
    std::swap(jugadores[i + 1], jugadores[fin]);
    return i + 1;
}
