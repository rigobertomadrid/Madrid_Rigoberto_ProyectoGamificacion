#include "ColaPreguntasCiencia.h"

ColaPreguntasCiencia::ColaPreguntasCiencia() {
}

void ColaPreguntasCiencia::encolar(const PreguntaCiencia& p) {
    datos.append(p);
}

bool ColaPreguntasCiencia::hayPregunta() const {
    return indice >= 0 && indice < datos.size();
}

PreguntaCiencia ColaPreguntasCiencia::actual() const {
    if (indice >= 0 && indice < datos.size())
        return datos[indice];
    return PreguntaCiencia();
}

void ColaPreguntasCiencia::avanzar() {
    if (indice < datos.size())
        indice++;
}

bool ColaPreguntasCiencia::finalizada() const {
    return indice >= datos.size();
}

int ColaPreguntasCiencia::indiceActual() const {
    return indice;
}
