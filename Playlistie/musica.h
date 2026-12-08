#ifndef MUSICA_H
#define MUSICA_H

#include <QString>

class Musica
{
private:
    QString nome;
    QString artista;

public:
    // Construtor
    Musica(QString nome, QString artista);

    QString getNome() const;
    QString getArtista() const;

    bool operator==(const Musica &outra) const;
};

#endif
