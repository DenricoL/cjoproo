#include "mainwindow.h"

#include <QApplication>
#include <QColor>
#include <QFont>
#include <QPalette>
#include <QStyleFactory>

int main(int argc, char *argv[])
{
    // Inicializando a aplicação Qt
    QApplication app(argc, argv);
    app.setStyle(QStyleFactory::create("Fusion"));
    app.setFont(QFont("Segoe UI", 10));

    // Paleta escura base para diálogo e controles nativos do Fusion
    QPalette darkPalette;
    darkPalette.setColor(QPalette::Window, QColor("#0D1017"));
    darkPalette.setColor(QPalette::WindowText, QColor("#E8ECF4"));
    darkPalette.setColor(QPalette::Base, QColor("#0F131C"));
    darkPalette.setColor(QPalette::AlternateBase, QColor("#161B26"));
    darkPalette.setColor(QPalette::ToolTipBase, QColor("#1A2030"));
    darkPalette.setColor(QPalette::ToolTipText, QColor("#E8ECF4"));
    darkPalette.setColor(QPalette::Text, QColor("#E8ECF4"));
    darkPalette.setColor(QPalette::Button, QColor("#1E2434"));
    darkPalette.setColor(QPalette::ButtonText, QColor("#E8ECF4"));
    darkPalette.setColor(QPalette::Highlight, QColor("#7C5CFF"));
    darkPalette.setColor(QPalette::HighlightedText, QColor("#FFFFFF"));
    darkPalette.setColor(QPalette::PlaceholderText, QColor("#6E7891"));
    app.setPalette(darkPalette);

    // Criando o objeto da janela principal e mostrando
    MainWindow janela;
    janela.show();

    return app.exec();
}
