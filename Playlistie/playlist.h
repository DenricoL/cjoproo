#ifndef PLAYLIST_H
#define PLAYLIST_H

#include <QString>
#include <QVector>
#include "musica.h"

class Playlist
{
private:
    QString nome;
    QVector<Musica> musicas; // vetor que armazena objetos da classe Musica

public:
    Playlist(QString nome);

    void adicionarMusica(const Musica &musica); // adiciona no vetor
    void removerMusica(int indice);             // remove pelo indice
    bool contemMusica(const Musica &musica) const;

    QString getNome() const;
    int getQuantidadeMusicas() const;
    QVector<Musica> getMusicas() const;
};

#endif
