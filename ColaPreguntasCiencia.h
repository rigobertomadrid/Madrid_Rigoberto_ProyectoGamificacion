#ifndef COLAPREGUNTASCIENCIA_H
#define COLAPREGUNTASCIENCIA_H

#include <QString>
#include <QVector>

struct PreguntaCiencia {
    QString enunciado;
    QString opA;
    QString opB;
    QString opC;
    QString opD;
    QString letraCorrecta;
};

class ColaPreguntasCiencia{

public:
    ColaPreguntasCiencia();
    void encolar(const PreguntaCiencia& p);
    bool hayPregunta() const;
    PreguntaCiencia actual() const;
    void avanzar();
    bool finalizada() const;
    int indiceActual() const;

private:
    QVector<PreguntaCiencia> datos;
    int indice = 0;
};

#endif // COLAPREGUNTASCIENCIA_H
