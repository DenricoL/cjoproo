#pragma once
#include <string>
#include <vector>
#include "Platform.h"
#include "raylib.h"

enum class SpikeDirection {
    UP,
    LEFT,
    RIGHT
};

struct Spike {
    Rectangle rect{};
    SpikeDirection dir = SpikeDirection::UP;

    Rectangle GetHurtbox() const;
    void Draw() const;
};

struct DashCrystal {
    Vector2 position{};
    float radius = 14.0f;
    float respawnTimer = 0.0f;

    bool IsActive() const { return respawnTimer <= 0.0f; }
};

struct SpringPad {
    Rectangle rect{};
    float bounceTimer = 0.0f;
};

class Level {
private:
    int index = 0;
    std::string title;
    std::string hintText;
    std::string altitudeLabel;

    Vector2 spawnPoint{ 80.0f, 590.0f };
    Rectangle goalRect{ 1150.0f, 120.0f, 44.0f, 58.0f };
    Rectangle worldBounds{ 0.0f, 0.0f, 1280.0f, 720.0f };

    Color skyTop{ 14, 18, 42, 255 };
    Color skyBottom{ 34, 52, 92, 255 };
    Color accentColor{ 96, 178, 255, 255 };

    std::vector<Platform> platforms;
    std::vector<Spike> spikes;
    std::vector<DashCrystal> dashCrystals;
    std::vector<SpringPad> springs;

    // Montagem das fases (dados) e atalhos para adicionar objetos
    void LoadLevel1();
    void LoadLevel2();
    void LoadLevel3();
    void LoadLevel4();
    void AddPlatform(float x, float y, float w, float h, PlatformType type);
    void AddSpike(float x, float y, float w, float h, SpikeDirection dir);
    void AddSpring(float x, float y, float w, float h);
    void AddCrystal(float x, float y);

    // Cenario decorativo
    void DrawAraucaria(float baseX, float baseY, float scale, Color color) const;
    void DrawTrailSign(float x, float groundY) const;
    void DrawCampusSummit(float groundY) const;

public:
    static constexpr int TOTAL_LEVELS = 4;

    Level() = default;

    void Load(int levelIndex);
    void ResetInteractiveObjects();
    void Update(float dt);
    void DrawBackground() const;
    void DrawWorld() const;

    int GetIndex() const;
    const std::string& GetTitle() const;
    const std::string& GetHintText() const;
    const std::string& GetAltitudeLabel() const;
    Vector2 GetSpawnPoint() const;
    Rectangle GetGoalRect() const;
    Rectangle GetWorldBounds() const;
    Color GetAccentColor() const;

    const std::vector<Platform>& GetPlatforms() const;
    const std::vector<Spike>& GetSpikes() const;
    std::vector<DashCrystal>& GetDashCrystals();
    std::vector<SpringPad>& GetSprings();
};
