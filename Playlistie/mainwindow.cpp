#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QEvent>
#include <QInputDialog>
#include <QLabel>
#include <QListWidgetItem>
#include <QMessageBox>
#include <QPainter>
#include <QPainterPath>
#include <QPixmap>
#include <QShortcut>
#include <QSignalBlocker>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->listaMusicas->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->listaMusicas->setTextElideMode(Qt::ElideRight);
    ui->listaPlaylists->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->listaPlaylists->setTextElideMode(Qt::ElideRight);

    QPixmap arrowPix(14, 14);
    arrowPix.fill(Qt::transparent);
    {
        QPainter painter(&arrowPix);
        painter.setRenderHint(QPainter::Antialiasing, true);
        painter.setPen(QPen(QColor("#A3ADC2"), 1.8, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        QPainterPath chevron;
        chevron.moveTo(3, 5);
        chevron.lineTo(7, 9.5);
        chevron.lineTo(11, 5);
        painter.drawPath(chevron);
    }
    comboArrow = new QLabel(ui->comboPlaylists);
    comboArrow->setPixmap(arrowPix);
    comboArrow->setFixedSize(14, 14);
    comboArrow->setAttribute(Qt::WA_TransparentForMouseEvents);
    comboArrow->setStyleSheet("background: transparent; border: none;");
    ui->comboPlaylists->installEventFilter(this);

    aplicarEstilo();
    conectarSinais();
    atualizarListaMusicas();
    atualizarListaPlaylistAtual();
    atualizarResumo();
    ui->statusbar->showMessage("Pronto para adicionar músicas e criar playlists.");
}

MainWindow::~MainWindow()
{
    delete ui;
}

bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == ui->comboPlaylists && comboArrow
        && (event->type() == QEvent::Resize || event->type() == QEvent::Show)) {
        comboArrow->move(ui->comboPlaylists->width() - 24,
                         (ui->comboPlaylists->height() - comboArrow->height()) / 2);
    }
    return QMainWindow::eventFilter(watched, event);
}

void MainWindow::conectarSinais()
{
    connect(ui->btnAdicionar, &QPushButton::clicked, this, &MainWindow::adicionarMusica);
    connect(ui->inputMusica, &QLineEdit::returnPressed, this, [this]() {
        if (ui->inputArtista->text().trimmed().isEmpty()) {
            ui->inputArtista->setFocus();
        } else {
            adicionarMusica();
        }
    });
    connect(ui->inputArtista, &QLineEdit::returnPressed, this, &MainWindow::adicionarMusica);

    connect(ui->inputFiltro, &QLineEdit::textChanged, this, &MainWindow::atualizarListaMusicas);
    connect(ui->btnRemoverBiblioteca, &QPushButton::clicked, this, &MainWindow::removerMusicaDaBiblioteca);
    connect(ui->btnAdicionarPlaylist, &QPushButton::clicked, this, &MainWindow::adicionarMusicaNaPlaylist);
    connect(ui->listaMusicas, &QListWidget::itemDoubleClicked, this, [this](QListWidgetItem *) {
        adicionarMusicaNaPlaylist();
    });

    connect(ui->btnCriarPlaylist, &QPushButton::clicked, this, &MainWindow::criarPlaylist);
    connect(ui->inputPlaylist, &QLineEdit::returnPressed, this, &MainWindow::criarPlaylist);
    connect(ui->btnExcluirPlaylist, &QPushButton::clicked, this, &MainWindow::excluirPlaylist);
    connect(ui->comboPlaylists, &QComboBox::currentIndexChanged, this, [this](int) {
        atualizarListaPlaylistAtual();
    });
    connect(ui->btnRemoverMusica, &QPushButton::clicked, this, &MainWindow::removerMusicaDaPlaylist);

    auto *atalhoRemoverBiblioteca = new QShortcut(QKeySequence::Delete, ui->listaMusicas);
    atalhoRemoverBiblioteca->setContext(Qt::WidgetShortcut);
    connect(atalhoRemoverBiblioteca, &QShortcut::activated, this, &MainWindow::removerMusicaDaBiblioteca);

    auto *atalhoRemoverPlaylist = new QShortcut(QKeySequence::Delete, ui->listaPlaylists);
    atalhoRemoverPlaylist->setContext(Qt::WidgetShortcut);
    connect(atalhoRemoverPlaylist, &QShortcut::activated, this, &MainWindow::removerMusicaDaPlaylist);
}

void MainWindow::adicionarMusica()
{
    const QString nome = ui->inputMusica->text().trimmed();
    const QString artista = ui->inputArtista->text().trimmed();

    if (nome.isEmpty()) {
        QMessageBox::warning(this, "Campo obrigatório", "Informe o nome da música.");
        ui->inputMusica->setFocus();
        return;
    }

    if (artista.isEmpty()) {
        QMessageBox::warning(this, "Campo obrigatório", "Informe o nome do artista.");
        ui->inputArtista->setFocus();
        return;
    }

    const Musica novaMusica(nome, artista);
    if (biblioteca.contains(novaMusica)) {
        QMessageBox::information(this, "Música já cadastrada",
                                 "Essa música já está na sua biblioteca.");
        ui->inputMusica->setFocus();
        ui->inputMusica->selectAll();
        return;
    }

    biblioteca.append(novaMusica);
    const int novoIndice = biblioteca.size() - 1;

    if (!ui->inputFiltro->text().isEmpty()) {
        QSignalBlocker blocker(ui->inputFiltro);
        ui->inputFiltro->clear();
    }

    atualizarListaMusicas();

    for (int i = 0; i < ui->listaMusicas->count(); ++i) {
        if (ui->listaMusicas->item(i)->data(Qt::UserRole).toInt() == novoIndice) {
            ui->listaMusicas->setCurrentRow(i);
            break;
        }
    }

    ui->inputMusica->clear();
    ui->inputArtista->clear();
    ui->inputMusica->setFocus();
    atualizarResumo();
    ui->statusbar->showMessage(QString("Música \"%1\" de %2 adicionada à biblioteca.")
                                   .arg(nome, artista), 4000);
}

void MainWindow::removerMusicaDaBiblioteca()
{
    const int idxBiblioteca = indiceBibliotecaSelecionado();
    if (idxBiblioteca < 0) {
        QMessageBox::information(this, "Nenhuma música selecionada",
                                 "Selecione uma música na biblioteca para excluir.");
        return;
    }

    const Musica musicaRemovida = biblioteca.at(idxBiblioteca);
    biblioteca.removeAt(idxBiblioteca);

    atualizarListaMusicas();
    atualizarResumo();
    ui->statusbar->showMessage(QString("Música \"%1\" removida da biblioteca.")
                                   .arg(musicaRemovida.getNome()), 4000);
}

void MainWindow::criarPlaylist()
{
    QString nome = ui->inputPlaylist->text().trimmed();

    if (nome.isEmpty()) {
        bool ok = false;
        nome = QInputDialog::getText(this, "Nova playlist",
                                     "Nome da playlist:",
                                     QLineEdit::Normal, "", &ok).trimmed();
        if (!ok || nome.isEmpty()) {
            return;
        }
    }

    const int existente = buscarPlaylistPorNome(nome);
    if (existente >= 0) {
        QMessageBox::information(this, "Playlist já existe",
                                 QString("Já existe uma playlist chamada \"%1\".")
                                     .arg(playlists.at(existente).getNome()));
        ui->comboPlaylists->setCurrentIndex(existente);
        ui->inputPlaylist->setFocus();
        ui->inputPlaylist->selectAll();
        return;
    }

    playlists.append(Playlist(nome));
    ui->inputPlaylist->clear();

    const int novoIndice = playlists.size() - 1;
    atualizarComboPlaylists(novoIndice);
    atualizarListaPlaylistAtual();
    atualizarResumo();
    ui->statusbar->showMessage(QString("Playlist \"%1\" criada.").arg(nome), 4000);
}

void MainWindow::excluirPlaylist()
{
    const int idxPlaylist = indicePlaylistSelecionada();
    if (idxPlaylist < 0) {
        QMessageBox::information(this, "Nenhuma playlist selecionada",
                                 "Crie ou selecione uma playlist para excluir.");
        return;
    }

    const QString nomePlaylist = playlists.at(idxPlaylist).getNome();
    const auto resposta = QMessageBox::question(
        this,
        "Excluir playlist",
        QString("Deseja realmente excluir a playlist \"%1\"?").arg(nomePlaylist),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No);

    if (resposta != QMessageBox::Yes) {
        return;
    }

    playlists.removeAt(idxPlaylist);
    const int proximoIndice = playlists.isEmpty() ? -1 : qMin(idxPlaylist, playlists.size() - 1);
    atualizarComboPlaylists(proximoIndice);
    atualizarListaPlaylistAtual();
    atualizarResumo();
    ui->statusbar->showMessage(QString("Playlist \"%1\" excluída.").arg(nomePlaylist), 4000);
}

void MainWindow::adicionarMusicaNaPlaylist()
{
    const int idxPlaylist = indicePlaylistSelecionada();
    if (idxPlaylist < 0) {
        QMessageBox::information(this, "Nenhuma playlist selecionada",
                                 "Crie ou selecione uma playlist antes de adicionar músicas.");
        ui->inputPlaylist->setFocus();
        return;
    }

    const int idxBiblioteca = indiceBibliotecaSelecionado();
    if (idxBiblioteca < 0) {
        QMessageBox::information(this, "Nenhuma música selecionada",
                                 "Selecione uma música da biblioteca para adicionar à playlist.");
        return;
    }

    const Musica &musica = biblioteca.at(idxBiblioteca);
    Playlist &playlist = playlists[idxPlaylist];

    if (playlist.contemMusica(musica)) {
        ui->statusbar->showMessage(QString("\"%1\" já está na playlist \"%2\".")
                                       .arg(musica.getNome(), playlist.getNome()), 4000);
        return;
    }

    playlist.adicionarMusica(musica);
    atualizarComboPlaylists(idxPlaylist);
    atualizarListaPlaylistAtual();
    ui->statusbar->showMessage(QString("\"%1\" adicionada à playlist \"%2\".")
                                   .arg(musica.getNome(), playlist.getNome()), 4000);
}

void MainWindow::removerMusicaDaPlaylist()
{
    const int idxPlaylist = indicePlaylistSelecionada();
    if (idxPlaylist < 0) {
        QMessageBox::information(this, "Nenhuma playlist selecionada",
                                 "Selecione uma playlist primeiro.");
        return;
    }

    const int idxMusica = ui->listaPlaylists->currentRow();
    if (idxMusica < 0 || idxMusica >= playlists.at(idxPlaylist).getQuantidadeMusicas()) {
        QMessageBox::information(this, "Nenhuma música selecionada",
                                 "Selecione uma música dentro da playlist para remover.");
        return;
    }

    const QString nomeMusica = playlists.at(idxPlaylist).getMusicas().at(idxMusica).getNome();
    playlists[idxPlaylist].removerMusica(idxMusica);

    atualizarComboPlaylists(idxPlaylist);
    atualizarListaPlaylistAtual();

    if (ui->listaPlaylists->count() > 0) {
        ui->listaPlaylists->setCurrentRow(qMin(idxMusica, ui->listaPlaylists->count() - 1));
    }

    ui->statusbar->showMessage(QString("\"%1\" removida da playlist \"%2\".")
                                   .arg(nomeMusica, playlists.at(idxPlaylist).getNome()), 4000);
}

void MainWindow::atualizarListaMusicas()
{
    const int selecaoAnterior = indiceBibliotecaSelecionado();
    const QString filtro = ui->inputFiltro->text().trimmed();

    ui->listaMusicas->clear();

    for (int i = 0; i < biblioteca.size(); ++i) {
        const Musica &m = biblioteca.at(i);
        if (!filtro.isEmpty()
            && !m.getNome().contains(filtro, Qt::CaseInsensitive)
            && !m.getArtista().contains(filtro, Qt::CaseInsensitive)) {
            continue;
        }

        auto *item = new QListWidgetItem(QString("♪   %1  —  %2").arg(m.getNome(), m.getArtista()));
        item->setData(Qt::UserRole, i);
        ui->listaMusicas->addItem(item);

        if (i == selecaoAnterior) {
            ui->listaMusicas->setCurrentItem(item);
        }
    }

    const int total = biblioteca.size();
    ui->labelContagemBiblioteca->setText(
        total == 1 ? "1 música" : QString("%1 músicas").arg(total));
}

void MainWindow::atualizarListaPlaylistAtual()
{
    ui->listaPlaylists->clear();

    const int idxPlaylist = indicePlaylistSelecionada();
    if (idxPlaylist < 0) {
        ui->labelContagemPlaylist->setText("0 faixas");
        return;
    }

    const QVector<Musica> musicas = playlists.at(idxPlaylist).getMusicas();
    for (int i = 0; i < musicas.size(); ++i) {
        const Musica &m = musicas.at(i);
        ui->listaPlaylists->addItem(
            QString("%1.  %2  —  %3").arg(i + 1).arg(m.getNome(), m.getArtista()));
    }

    const int total = musicas.size();
    ui->labelContagemPlaylist->setText(
        total == 1 ? "1 faixa" : QString("%1 faixas").arg(total));
}

void MainWindow::atualizarComboPlaylists(int indiceSelecionado)
{
    QSignalBlocker blocker(ui->comboPlaylists);
    ui->comboPlaylists->clear();

    for (const Playlist &p : playlists) {
        const int qtd = p.getQuantidadeMusicas();
        const QString sufixo = qtd == 1 ? "1 faixa" : QString("%1 faixas").arg(qtd);
        ui->comboPlaylists->addItem(QString("%1 (%2)").arg(p.getNome(), sufixo));
    }

    if (indiceSelecionado >= 0 && indiceSelecionado < playlists.size()) {
        ui->comboPlaylists->setCurrentIndex(indiceSelecionado);
    } else if (!playlists.isEmpty()) {
        ui->comboPlaylists->setCurrentIndex(0);
    } else {
        ui->comboPlaylists->setCurrentIndex(-1);
    }
}

void MainWindow::atualizarResumo()
{
    const int qtdMusicas = biblioteca.size();
    const int qtdPlaylists = playlists.size();

    const QString txtMusicas = qtdMusicas == 1 ? "1 música" : QString("%1 músicas").arg(qtdMusicas);
    const QString txtPlaylists = qtdPlaylists == 1 ? "1 playlist" : QString("%1 playlists").arg(qtdPlaylists);

    ui->labelResumo->setText(QString("%1 • %2").arg(txtMusicas, txtPlaylists));
}

int MainWindow::indiceBibliotecaSelecionado() const
{
    QListWidgetItem *item = ui->listaMusicas->currentItem();
    if (!item) {
        return -1;
    }
    const int idx = item->data(Qt::UserRole).toInt();
    return (idx >= 0 && idx < biblioteca.size()) ? idx : -1;
}

int MainWindow::indicePlaylistSelecionada() const
{
    const int idx = ui->comboPlaylists->currentIndex();
    return (idx >= 0 && idx < playlists.size()) ? idx : -1;
}

int MainWindow::buscarPlaylistPorNome(const QString &nome) const
{
    for (int i = 0; i < playlists.size(); ++i) {
        if (playlists.at(i).getNome().compare(nome, Qt::CaseInsensitive) == 0) {
            return i;
        }
    }
    return -1;
}

void MainWindow::aplicarEstilo()
{
    setStyleSheet(R"(
        QMainWindow, QWidget#centralwidget {
            background-color: #0D1017;
            color: #E8ECF4;
        }

        QLabel#labelTitulo {
            font-size: 24px;
            font-weight: 700;
            color: #FFFFFF;
            letter-spacing: 0.3px;
        }

        QLabel#labelSubtitulo {
            font-size: 12px;
            color: #8B95AA;
        }

        QLabel#labelResumo {
            background-color: #1A1F2E;
            color: #C4B5FD;
            border: 1px solid #2D354C;
            border-radius: 14px;
            padding: 6px 14px;
            font-size: 12px;
            font-weight: 600;
        }

        QFrame#cardAdicionar,
        QFrame#cardBiblioteca,
        QFrame#cardPlaylists {
            background-color: #151A26;
            border: 1px solid #252C3F;
            border-radius: 14px;
        }

        QLabel#labelAdicionar,
        QLabel#labelBiblioteca,
        QLabel#labelPlaylists {
            font-size: 15px;
            font-weight: 700;
            color: #F1F5F9;
        }

        QLabel#labelContagemBiblioteca,
        QLabel#labelContagemPlaylist {
            background-color: #21283B;
            color: #9FB0CC;
            border: 1px solid #2E3750;
            border-radius: 10px;
            padding: 3px 10px;
            font-size: 11px;
            font-weight: 600;
        }

        QLineEdit, QComboBox {
            background-color: #0E121B;
            color: #E8ECF4;
            border: 1px solid #2B3349;
            border-radius: 8px;
            padding: 8px 12px;
            font-size: 13px;
            selection-background-color: #7C5CFF;
            selection-color: #FFFFFF;
        }

        QLineEdit:focus, QComboBox:focus {
            border: 1px solid #7C5CFF;
            background-color: #101521;
        }

        QComboBox {
            padding-right: 32px;
        }

        QComboBox::drop-down {
            border: none;
            width: 28px;
        }

        QComboBox::down-arrow {
            image: none;
            border: none;
            width: 0px;
            height: 0px;
        }

        QComboBox QAbstractItemView {
            background-color: #151A26;
            color: #E8ECF4;
            border: 1px solid #2E3750;
            border-radius: 8px;
            selection-background-color: #2D2654;
            selection-color: #FFFFFF;
            padding: 4px;
            outline: 0;
        }

        QListWidget {
            background-color: #0E121B;
            color: #E8ECF4;
            border: 1px solid #232A3C;
            border-radius: 10px;
            padding: 6px;
            font-size: 13px;
            outline: 0;
        }

        QListWidget::item {
            padding: 9px 12px;
            margin: 2px 0px;
            border-radius: 7px;
            color: #DCE3F0;
        }

        QListWidget::item:hover {
            background-color: #1A2133;
        }

        QListWidget::item:selected {
            background-color: #2A2352;
            color: #FFFFFF;
            border-left: 3px solid #8B5CF6;
        }

        QPushButton {
            border-radius: 8px;
            padding: 8px 15px;
            font-size: 13px;
            font-weight: 600;
        }

        QPushButton#btnAdicionar,
        QPushButton#btnAdicionarPlaylist {
            background-color: #7C5CFF;
            color: #FFFFFF;
            border: 1px solid #8D70FF;
        }

        QPushButton#btnAdicionar:hover,
        QPushButton#btnAdicionarPlaylist:hover {
            background-color: #8C6FFF;
        }

        QPushButton#btnAdicionar:pressed,
        QPushButton#btnAdicionarPlaylist:pressed {
            background-color: #6747E6;
        }

        QPushButton#btnCriarPlaylist {
            background-color: #22293B;
            color: #E8ECF4;
            border: 1px solid #343F5A;
        }

        QPushButton#btnCriarPlaylist:hover {
            background-color: #2B344B;
            border-color: #465375;
        }

        QPushButton#btnCriarPlaylist:pressed {
            background-color: #1C2232;
        }

        QPushButton#btnRemoverBiblioteca,
        QPushButton#btnRemoverMusica,
        QPushButton#btnExcluirPlaylist {
            background-color: #261A22;
            color: #FCA5A5;
            border: 1px solid #4A2835;
        }

        QPushButton#btnRemoverBiblioteca:hover,
        QPushButton#btnRemoverMusica:hover,
        QPushButton#btnExcluirPlaylist:hover {
            background-color: #36202C;
            border-color: #6B3348;
        }

        QPushButton#btnRemoverBiblioteca:pressed,
        QPushButton#btnRemoverMusica:pressed,
        QPushButton#btnExcluirPlaylist:pressed {
            background-color: #2B1721;
        }

        QScrollBar:vertical {
            background: transparent;
            width: 8px;
            margin: 4px 0px;
        }

        QScrollBar::handle:vertical {
            background: #2C354D;
            border-radius: 4px;
            min-height: 24px;
        }

        QScrollBar::handle:vertical:hover {
            background: #3D4A6B;
        }

        QScrollBar::add-line:vertical,
        QScrollBar::sub-line:vertical,
        QScrollBar::add-page:vertical,
        QScrollBar::sub-page:vertical {
            height: 0px;
            background: none;
        }

        QStatusBar {
            background-color: #0B0E14;
            color: #93A0B8;
            border-top: 1px solid #1E2434;
            padding: 4px 12px;
            font-size: 12px;
        }

        QMessageBox, QInputDialog {
            background-color: #151A26;
            color: #E8ECF4;
        }

        QMessageBox QLabel, QInputDialog QLabel {
            color: #E8ECF4;
            font-size: 13px;
        }

        QMessageBox QPushButton, QInputDialog QPushButton {
            background-color: #22293B;
            color: #E8ECF4;
            border: 1px solid #343F5A;
            min-width: 78px;
        }

        QMessageBox QPushButton:hover, QInputDialog QPushButton:hover {
            background-color: #2E3852;
        }
    )");
}
