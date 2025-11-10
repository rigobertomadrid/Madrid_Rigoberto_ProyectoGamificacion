#ifndef COLAPREGUNTASPOLITICA_H
#define COLAPREGUNTASPOLITICA_H

#include <QString>
#include <QVector>

struct PreguntaPolitica {
    QString enunciado;
    QString opA;
    QString opB;
    QString opC;
    QString opD;
    QString letraCorrecta;
};

class ColaPreguntasPolitica {

public:
    ColaPreguntasPolitica();
    void encolar(const PreguntaPolitica &p);
    bool hayPregunta() const;
    PreguntaPolitica actual() const;
    void avanzar();
    bool finalizada() const;
    int indiceActual() const;

private:
    QVector<PreguntaPolitica> datos;
    int indice = 0;
};

#endif // COLAPREGUNTASPOLITICA_H
