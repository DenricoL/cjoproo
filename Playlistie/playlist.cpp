#include "playlist.h"

Playlist::Playlist(QString nome)
{
    this->nome = nome;
}

void Playlist::adicionarMusica(const Musica &musica)
{
    musicas.push_back(musica); // adiciona um objeto ao vetor
}

void Playlist::removerMusica(int indice)
{
    if (indice >= 0 && indice < musicas.size())
    {
        musicas.removeAt(indice); // remove a musica pelo indice
    }
}

bool Playlist::contemMusica(const Musica &musica) const
{
    return musicas.contains(musica);
}

QString Playlist::getNome() const
{
    return nome; // retorna o nome da playlist
}

int Playlist::getQuantidadeMusicas() const
{
    return musicas.size(); // mostra o total de musicas
}

QVector<Musica> Playlist::getMusicas() const
{
    return musicas; // retorna as musicas armazenadas
}
