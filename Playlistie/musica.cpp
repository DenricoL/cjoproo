#include "musica.h"

Musica::Musica(QString nome, QString artista)
{
    this->nome = nome;
    this->artista = artista;
}

QString Musica::getNome() const
{
    return nome;
}

QString Musica::getArtista() const
{
    return artista;
}

bool Musica::operator==(const Musica &outra) const
{
    return nome.compare(outra.nome, Qt::CaseInsensitive) == 0
        && artista.compare(outra.artista, Qt::CaseInsensitive) == 0;
}
