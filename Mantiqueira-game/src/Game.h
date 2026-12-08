#pragma once
#include <string>
#include "Level.h"
#include "Player.h"
#include "raylib.h"

// Telas do jogo (maquina de estados simples)
enum class GameState {
    MENU,
    PLAYING,
    PAUSED,
    LEVEL_CLEAR,
    VICTORY
};

// Controla o fluxo: menu, fases, camera, contagem de mortes e telas de texto.
class Game {
private:
    static constexpr int SCREEN_WIDTH = 1280;
    static constexpr int SCREEN_HEIGHT = 720;

    GameState state = GameState::MENU;
    Level level;
    Player player;
    Camera2D camera{};

    int currentLevel = 0;
    int deaths = 0;
    float levelTime = 0.0f;
    float totalTime = 0.0f;
    float fade = 0.0f; // escurecimento rapido ao trocar de tela
    bool shouldQuit = false;

    void ResetToMenu();
    void StartLevel(int levelIndex);
    void NewGame();
    void UpdateCamera(float dt, bool snap);

    // Desenho de telas (helpers de texto no .cpp)
    void DrawMenu() const;
    void DrawHUD() const;
    void DrawPause() const;
    void DrawLevelClear() const;
    void DrawVictory() const;

public:
    void Initialize();
    bool ShouldExit() const { return shouldQuit || WindowShouldClose(); }
    void Update(float dt);
    void Draw() const;
};
