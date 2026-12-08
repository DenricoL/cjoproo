#include "Game.h"
#include <algorithm>
#include <cmath>

namespace {
// Texto centralizado na horizontal
void DrawCentered(const std::string& text, int y, int size, Color color) {
    DrawText(text.c_str(), (1280 - MeasureText(text.c_str(), size)) / 2, y, size, color);
}

// Caixa escura com borda, usada em pausa/fim de fase/vitoria
void DrawDialog(Rectangle box, Color border) {
    DrawRectangle(0, 0, 1280, 720, Color{ 8, 12, 24, 190 });
    DrawRectangleRec(box, Color{ 18, 24, 44, 245 });
    DrawRectangleLinesEx(box, 2.5f, border);
}

std::string FormatTime(float seconds) { // 75.3 -> "01:15.30"
    int cs = std::max(0, (int)(seconds * 100.0f));
    return TextFormat("%02d:%02d.%02d", cs / 6000, (cs / 100) % 60, cs % 100);
}

const Color ACCENT{ 185, 120, 92, 255 };
const Color LIGHT{ 188, 218, 255, 255 };
} // namespace

// =====================================================================
//  Inicio, fim e troca de estados
// =====================================================================
void Game::Initialize() {
    camera.offset = { SCREEN_WIDTH * 0.5f, SCREEN_HEIGHT * 0.5f };
    camera.zoom = 1.0f;
    ResetToMenu();
}

void Game::ResetToMenu() {
    player.Spawn(Vector2{ 985.0f, 540.0f }); // personagem no menu
    player.SetFacing(1);
    fade = 0.45f;
    state = GameState::MENU;
}

void Game::NewGame() {
    totalTime = 0.0f;
    deaths = 0;
    StartLevel(0);
}

void Game::StartLevel(int levelIndex) {
    currentLevel = std::clamp(levelIndex, 0, Level::TOTAL_LEVELS - 1);
    level.Load(currentLevel);
    player.Spawn(level.GetSpawnPoint());
    levelTime = 0.0f;
    fade = 0.45f;
    UpdateCamera(0.0f, true);
    state = GameState::PLAYING;
}

// atualiza a camera para seguir o jogdador
void Game::UpdateCamera(float dt, bool snap) {
    Rectangle b = level.GetWorldBounds();
    float halfW = SCREEN_WIDTH * 0.5f, halfH = SCREEN_HEIGHT * 0.5f;

    Vector2 target = player.GetCenter();
    target.x = std::clamp(target.x, b.x + halfW, std::max(b.x + halfW, b.x + b.width - halfW));
    target.y = std::clamp(target.y, b.y + halfH, std::max(b.y + halfH, b.y + b.height - halfH));

    if (snap) {
        camera.target = target;
    } else { // suaviza: anda uma fracao da distancia a cada quadro
        float t = 1.0f - std::exp(-8.0f * dt);
        camera.target.x += (target.x - camera.target.x) * t;
        camera.target.y += (target.y - camera.target.y) * t;
    }
}

// =====================================================================
//  Update: cada estado trata suas proprias teclas
// =====================================================================
void Game::Update(float dt) {
    fade = std::max(0.0f, fade - dt * 1.6f);

    switch (state) {
    case GameState::MENU:
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) NewGame();
        if (IsKeyPressed(KEY_ESCAPE)) shouldQuit = true;
        break;

    case GameState::PLAYING: {
        if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_P)) { state = GameState::PAUSED; break; }
        if (IsKeyPressed(KEY_R)) { deaths++; StartLevel(currentLevel); break; }

        levelTime += dt;
        level.Update(dt);

        bool reachedGoal = false;
        if (player.Update(dt, level, reachedGoal)) deaths++;

        if (reachedGoal) {
            totalTime += levelTime;
            fade = 0.5f;
            state = (currentLevel + 1 >= Level::TOTAL_LEVELS) ? GameState::VICTORY
                                                              : GameState::LEVEL_CLEAR;
        } else {
            UpdateCamera(dt, false);
        }
        break;
    }

    case GameState::PAUSED:
        if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ENTER)) state = GameState::PLAYING;
        else if (IsKeyPressed(KEY_R)) StartLevel(currentLevel);
        else if (IsKeyPressed(KEY_M)) ResetToMenu();
        break;

    case GameState::LEVEL_CLEAR:
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) StartLevel(currentLevel + 1);
        else if (IsKeyPressed(KEY_R)) StartLevel(currentLevel);
        break;

    case GameState::VICTORY:
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) NewGame();
        else if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_M)) ResetToMenu();
        break;
    }
}

// =====================================================================
//  Draw
// =====================================================================
void Game::Draw() const {
    BeginDrawing();
    ClearBackground(Color{ 12, 16, 36, 255 });

    switch (state) {
    case GameState::MENU:
        DrawMenu();
        break;
    case GameState::VICTORY:
        DrawVictory();
        break;
    default: // PLAYING, PAUSED e LEVEL_CLEAR mostram a fase por tras
        level.DrawBackground();
        BeginMode2D(camera); // tudo entre Begin/EndMode2D e desenhado em coordenadas do mundo
        level.DrawWorld();
        player.Draw();
        EndMode2D();
        DrawHUD(); // HUD fora da camera: fica fixo na tela

        if (state == GameState::PAUSED) DrawPause();
        if (state == GameState::LEVEL_CLEAR) DrawLevelClear();
        break;
    }

    if (fade > 0.0f) {
        DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Fade(Color{ 10, 14, 28, 255 }, fade));
    }
    EndDrawing();
}

void Game::DrawMenu() const {
    // Cenario: ceu, montanhas, plato e o personagem
    DrawRectangleGradientV(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Color{ 16, 26, 48, 255 }, Color{ 74, 68, 98, 255 });
    DrawCircle(1045, 195, 118.0f, Color{ 244, 178, 126, 48 });
    DrawTriangle(Vector2{ -40, 720 }, Vector2{ 620, 720 }, Vector2{ 240, 330 }, Color{ 26, 36, 62, 210 });
    DrawTriangle(Vector2{ 340, 720 }, Vector2{ 1020, 720 }, Vector2{ 690, 265 }, Color{ 30, 42, 70, 225 });
    DrawTriangle(Vector2{ 720, 720 }, Vector2{ 1380, 720 }, Vector2{ 1065, 185 }, Color{ 24, 34, 58, 245 });
    DrawRectangle(840, 540, 440, 180, Color{ 30, 38, 56, 255 });
    DrawRectangle(840, 540, 440, 7, Color{ 102, 148, 110, 255 });
    player.Draw();

    // Titulo e botoes
    DrawRectangle(0, 0, 720, SCREEN_HEIGHT, Color{ 12, 18, 36, 115 });
    DrawText("Campos do Jordao", 78, 66, 16, ACCENT);
    DrawText("MANTIQUEIRA", 76, 90, 64, WHITE);
    DrawText("Escale a serra antes da aula comecar!", 78, 168, 20, Color{ 196, 216, 240, 240 });
    DrawText("ENTER / ESPACO  -  iniciar escalada", 78, 290, 26, Color{ 245, 214, 134, 255 });
    DrawText("ESC  -  Sair", 78, 330, 22, LIGHT);

    // Controles
    DrawRectangle(76, 434, 560, 216, Color{ 14, 20, 38, 220 });
    DrawText("CONTROLES", 96, 450, 17, ACCENT);
    const char* rows[][2] = {
        { "Setas / W A S D", "Movimentar" },
        { "C / Espaco / K", "Pular / Wall Jump" },
        { "Z / Shift Esq / L", "Agarrar / Escalar" },
        { "X / J", "Dash (8 direcoes)" },
        { "R", "Reiniciar fase" },
        { "Esc / P", "Pausar" },
    };
    for (int i = 0; i < 6; i++) {
        DrawText(rows[i][0], 96, 480 + i * 26, 17, Color{ 238, 212, 168, 255 });
        DrawText(rows[i][1], 316, 480 + i * 26, 17, Color{ 208, 222, 242, 240 });
    }
}

void Game::DrawHUD() const {
    // Painel de fase (esquerda)
    DrawRectangle(16, 14, 372, 68, Color{ 12, 18, 34, 205 });
    DrawText((level.GetTitle() + " (" + level.GetAltitudeLabel() + ")").c_str(), 28, 22, 19, WHITE);
    DrawText(TextFormat("Tempo: %s   Mortes: %d", FormatTime(levelTime).c_str(), deaths),
             28, 49, 17, Color{ 188, 214, 246, 255 });

    // Painel de dash + stamina (direita)
    DrawRectangle(SCREEN_WIDTH - 256, 14, 240, 52, Color{ 12, 18, 34, 205 });
    DrawRectangle(SCREEN_WIDTH - 240, 26, 22, 22, player.CanDash() ? ACCENT : Color{ 102, 168, 218, 255 });
    DrawText("Stamina", SCREEN_WIDTH - 204, 18, 15, Color{ 200, 218, 248, 240 });

    float ratio = std::clamp(player.GetStamina() / player.GetMaxStamina(), 0.0f, 1.0f);
    DrawRectangle(SCREEN_WIDTH - 204, 38, 172, 14, Color{ 30, 38, 60, 255 });
    DrawRectangle(SCREEN_WIDTH - 204, 38, (int)(172.0f * ratio), 14,
                  ratio > 0.30f ? Color{ 118, 216, 148, 255 } : Color{ 245, 92, 92, 255 });

    // Dica da fase (rodape)
    const std::string& hint = level.GetHintText();
    int w = MeasureText(hint.c_str(), 17);
    DrawRectangle((SCREEN_WIDTH - w) / 2 - 14, SCREEN_HEIGHT - 36, w + 28, 26, Color{ 10, 14, 28, 185 });
    DrawText(hint.c_str(), (SCREEN_WIDTH - w) / 2, SCREEN_HEIGHT - 32, 17, Color{ 216, 230, 252, 240 });
}

void Game::DrawPause() const {
    DrawDialog({ 410, 210, 460, 260 }, ACCENT);
    DrawCentered("JOGO PAUSADO", 256, 34, WHITE);
    DrawCentered("ESC / P / ENTER - Continuar", 324, 21, LIGHT);
    DrawCentered("R - Reiniciar Trilha", 360, 21, LIGHT);
    DrawCentered("M - Voltar ao Menu", 396, 21, LIGHT);
}

void Game::DrawLevelClear() const {
    DrawDialog({ 380, 195, 520, 290 }, level.GetAccentColor());
    DrawCentered("TRECHO CONCLUIDO!", 244, 36, Color{ 132, 236, 178, 255 });
    DrawCentered("Tempo: " + FormatTime(levelTime) + "   |   Mortes: " + std::to_string(deaths), 310, 22, WHITE);
    DrawCentered("ENTER / ESPACO - Proxima Trilha", 378, 22, Color{ 245, 214, 134, 255 });
    DrawCentered("R - Repetir Trecho", 418, 19, LIGHT);
}

void Game::DrawVictory() const {
    DrawRectangleGradientV(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT, Color{ 24, 26, 54, 255 }, Color{ 112, 74, 92, 255 });
    DrawDialog({ 330, 170, 620, 355 }, ACCENT);
    DrawCentered("VOCE CHEGOU!!!", 222, 44, Color{ 252, 222, 146, 255 });
    DrawCentered("A aula esta prestes a comecar, parabens :)", 286, 20, WHITE);
    DrawCentered("Tempo Total: " + FormatTime(totalTime) + "   |   Mortes Totais: " + std::to_string(deaths),
                 344, 22, Color{ 148, 238, 208, 255 });
    DrawCentered("ENTER / ESPACO - Jogar Novamente   |   M - Menu", 434, 20, Color{ 216, 228, 250, 255 });
}
