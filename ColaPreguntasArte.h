#ifndef COLAPREGUNTASARTE_H
#define COLAPREGUNTASARTE_H

#include <QString>
#include <QVector>

struct PreguntaArte {
    QString enunciado;
    QString opA;
    QString opB;
    QString opC;
    QString opD;
    QString letraCorrecta;
};

class ColaPreguntasArte {

public:
    ColaPreguntasArte();
    void encolar(const PreguntaArte& p);
    bool hayPregunta() const;
    PreguntaArte actual() const;
    void avanzar();
    bool finalizada() const;
    int indiceActual() const;

private:
    QVector<PreguntaArte> datos;
    int indice = 0;
};

#endif // COLAPREGUNTASARTE_H
