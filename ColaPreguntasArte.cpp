#include "ColaPreguntasArte.h"

ColaPreguntasArte::ColaPreguntasArte() {
}

void ColaPreguntasArte::encolar(const PreguntaArte& p) {
    datos.append(p);
}

bool ColaPreguntasArte::hayPregunta() const {
    return indice >= 0 && indice < datos.size();
}

PreguntaArte ColaPreguntasArte::actual() const {
    if (indice >= 0 && indice < datos.size())
        return datos[indice];
    return PreguntaArte();
}

void ColaPreguntasArte::avanzar() {
    if (indice < datos.size())
        indice++;
}

bool ColaPreguntasArte::finalizada() const {
    return indice >= datos.size();
}

int ColaPreguntasArte::indiceActual() const {
    return indice;
}
