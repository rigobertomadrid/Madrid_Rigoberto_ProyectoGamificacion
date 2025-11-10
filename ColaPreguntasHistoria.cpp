#include "ColaPreguntasHistoria.h"

ColaPreguntasHistoria::ColaPreguntasHistoria()
    : indice(0)
{
}

void ColaPreguntasHistoria::encolar(const PreguntaHistoria &p) {
    datos.push_back(p);
}

bool ColaPreguntasHistoria::hayPregunta() const {
    return !datos.isEmpty() && indice >= 0 && indice < datos.size();
}

PreguntaHistoria ColaPreguntasHistoria::actual() const {
    if (!hayPregunta())
        return PreguntaHistoria{};
    return datos[indice];
}

void ColaPreguntasHistoria::avanzar() {
    if (indice + 1 < datos.size())
        ++indice;
    else
        indice = datos.size();
}

bool ColaPreguntasHistoria::finalizada() const {
    return datos.isEmpty() || indice >= datos.size();
}

int ColaPreguntasHistoria::indiceActual() const {
    return indice;
}
