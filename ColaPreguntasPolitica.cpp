#include "ColaPreguntasPolitica.h"

ColaPreguntasPolitica::ColaPreguntasPolitica() {
}

void ColaPreguntasPolitica::encolar(const PreguntaPolitica &p) {
    datos.append(p);
}

bool ColaPreguntasPolitica::hayPregunta() const {
    return indice >= 0 && indice < datos.size();
}

PreguntaPolitica ColaPreguntasPolitica::actual() const {
    if (indice >= 0 && indice < datos.size())
        return datos[indice];
    return PreguntaPolitica();
}

void ColaPreguntasPolitica::avanzar() {
    if (indice < datos.size())
        indice++;
}

bool ColaPreguntasPolitica::finalizada() const {
    return indice >= datos.size();
}

int ColaPreguntasPolitica::indiceActual() const {
    return indice;
}
