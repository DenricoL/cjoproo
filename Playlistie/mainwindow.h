#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVector>

#include "musica.h"
#include "playlist.h"

class QLabel;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private slots:
    void adicionarMusica();
    void removerMusicaDaBiblioteca();
    void criarPlaylist();
    void excluirPlaylist();
    void adicionarMusicaNaPlaylist();
    void removerMusicaDaPlaylist();
    void atualizarListaMusicas();
    void atualizarListaPlaylistAtual();

private:
    Ui::MainWindow *ui;
    QLabel *comboArrow = nullptr;
    QVector<Musica> biblioteca;
    QVector<Playlist> playlists;

    void conectarSinais();
    void aplicarEstilo();
    void atualizarComboPlaylists(int indiceSelecionado = -1);
    void atualizarResumo();
    int indiceBibliotecaSelecionado() const;
    int indicePlaylistSelecionada() const;
    int buscarPlaylistPorNome(const QString &nome) const;
};

#endif // MAINWINDOW_H
