#ifndef COLAPREGUNTASHISTORIA_H
#define COLAPREGUNTASHISTORIA_H

#include <QString>
#include <QVector>

struct PreguntaHistoria {
    QString enunciado;
    QString opA;
    QString opB;
    QString opC;
    QString opD;
    QString letraCorrecta;
};

class ColaPreguntasHistoria {

public:
    ColaPreguntasHistoria();
    void encolar(const PreguntaHistoria &p);
    bool hayPregunta() const;
    PreguntaHistoria actual() const;
    void avanzar();
    bool finalizada() const;
    int indiceActual() const;

private:
    QVector<PreguntaHistoria> datos;
    int indice = 0;
};

#endif // COLAPREGUNTASHISTORIA_H
