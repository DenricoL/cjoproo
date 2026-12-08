#include <algorithm>
#include "Game.h"
#include "raylib.h"

int main() {
    InitWindow(1280, 720, "Mantiqueira");
    SetExitKey(KEY_NULL); // ESC pausa o jogo em vez de fechar a janela
    SetTargetFPS(60);

    Game game;
    game.Initialize();

    // Laco principal: a cada quadro atualiza a logica e depois desenha
    while (!game.ShouldExit()) {
        float dt = std::min(GetFrameTime(), 0.05f); // limita dt para a fisica nao "explodir"
        game.Update(dt);
        game.Draw();
    }

    CloseWindow();
    return 0;
}
