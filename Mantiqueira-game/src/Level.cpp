#include "Level.h"
#include <algorithm>
#include <cmath>

Rectangle Spike::GetHurtbox() const {
    return Rectangle{
        rect.x + 4.0f,
        rect.y + 4.0f,
        std::max(4.0f, rect.width - 8.0f),
        std::max(4.0f, rect.height - 8.0f)
    };
}

void Spike::Draw() const {
    const Color baseColor{ 196, 54, 76, 255 };
    const Color tipColor{ 245, 232, 238, 255 };
    const float step = 12.0f;

    if (dir == SpikeDirection::UP) {
        int count = std::max(1, static_cast<int>(rect.width / step));
        float w = rect.width / static_cast<float>(count);
        for (int i = 0; i < count; ++i) {
            float sx = rect.x + static_cast<float>(i) * w;
            Vector2 p1{ sx, rect.y + rect.height };
            Vector2 p2{ sx + w * 0.5f, rect.y };
            Vector2 p3{ sx + w, rect.y + rect.height };
            DrawTriangle(p1, p3, p2, baseColor);
            DrawTriangle(Vector2{ sx + w * 0.25f, rect.y + rect.height * 0.5f },
                         Vector2{ sx + w * 0.75f, rect.y + rect.height * 0.5f }, p2, tipColor);
        }
    } else if (dir == SpikeDirection::LEFT) {
        int count = std::max(1, static_cast<int>(rect.height / step));
        float h = rect.height / static_cast<float>(count);
        for (int i = 0; i < count; ++i) {
            float sy = rect.y + static_cast<float>(i) * h;
            Vector2 p1{ rect.x + rect.width, sy };
            Vector2 p2{ rect.x, sy + h * 0.5f };
            Vector2 p3{ rect.x + rect.width, sy + h };
            DrawTriangle(p1, p2, p3, baseColor);
        }
    } else {
        int count = std::max(1, static_cast<int>(rect.height / step));
        float h = rect.height / static_cast<float>(count);
        for (int i = 0; i < count; ++i) {
            float sy = rect.y + static_cast<float>(i) * h;
            Vector2 p1{ rect.x, sy };
            Vector2 p2{ rect.x + rect.width, sy + h * 0.5f };
            Vector2 p3{ rect.x, sy + h };
            DrawTriangle(p1, p3, p2, baseColor);
        }
    }
}

void Level::AddPlatform(float x, float y, float w, float h, PlatformType type) {
    platforms.emplace_back(Rectangle{ x, y, w, h }, type);
}

void Level::AddSpike(float x, float y, float w, float h, SpikeDirection dir) {
    spikes.push_back(Spike{ Rectangle{ x, y, w, h }, dir });
}

void Level::AddSpring(float x, float y, float w, float h) {
    springs.push_back(SpringPad{ Rectangle{ x, y, w, h }, 0.0f });
}

void Level::AddCrystal(float x, float y) {
    dashCrystals.push_back(DashCrystal{ { x, y }, 14.0f, 0.0f });
}

void Level::LoadLevel1() {
    title = "Trilha 1: Pe da Serra";
    altitudeLabel = "700m";
    hintText = "Setas/WASD: Mover  |  C/Espaco/K: Pular  |  Z/Shift/L: Agarrar e Escalar  |  X/J: Dash";
    worldBounds = { 0.0f, 0.0f, 1280.0f, 720.0f };
    spawnPoint = { 76.0f, 590.0f };
    goalRect = { 1176.0f, 110.0f, 44.0f, 58.0f };
    skyTop = { 16, 26, 48, 255 };
    skyBottom = { 46, 72, 102, 255 };
    accentColor = { 128, 198, 146, 255 };

    AddPlatform(0, 648, 250, 72, PlatformType::GROUND);
    AddPlatform(310, 608, 210, 112, PlatformType::GROUND);
    AddPlatform(580, 536, 130, 20, PlatformType::ONE_WAY);

    AddPlatform(780, 340, 52, 380, PlatformType::CLIMBABLE_WALL);
    AddPlatform(640, 310, 110, 20, PlatformType::ONE_WAY);
    AddPlatform(880, 340, 150, 26, PlatformType::GROUND);
    AddPlatform(535, 236, 92, 20, PlatformType::ONE_WAY);

    AddPlatform(440, 172, 48, 290, PlatformType::CLIMBABLE_WALL);
    AddPlatform(488, 172, 96, 20, PlatformType::ONE_WAY);
    AddPlatform(700, 196, 140, 24, PlatformType::GROUND);
    AddPlatform(1040, 168, 240, 40, PlatformType::GROUND);

    AddSpike(392, 594, 48, 14, SpikeDirection::UP);
    AddSpike(766, 430, 14, 56, SpikeDirection::LEFT);
    AddSpike(932, 326, 46, 14, SpikeDirection::UP);
    AddSpike(488, 286, 14, 60, SpikeDirection::RIGHT);
    AddSpike(754, 182, 36, 14, SpikeDirection::UP);

    AddSpring(618, 520, 42, 16);
    AddCrystal(940, 134);
}

void Level::LoadLevel2() {
    title = "Trilha 2: Trevo do Pinhal";
    altitudeLabel = "900m";
    hintText = "dica: cristais verdes recuperam o dash...";
    worldBounds = { 0.0f, 0.0f, 1560.0f, 720.0f };
    spawnPoint = { 66.0f, 586.0f };
    goalRect = { 1492.0f, 122.0f, 44.0f, 58.0f };
    skyTop = { 22, 26, 54, 255 };
    skyBottom = { 64, 66, 108, 255 };
    accentColor = { 154, 206, 168, 255 };

    AddPlatform(0, 644, 210, 76, PlatformType::GROUND);
    AddPlatform(252, 594, 164, 24, PlatformType::GROUND);
    AddPlatform(444, 576, 118, 24, PlatformType::GROUND);

    AddPlatform(420, 196, 46, 288, PlatformType::CLIMBABLE_WALL);
    AddPlatform(586, 186, 46, 414, PlatformType::CLIMBABLE_WALL);
    AddPlatform(290, 200, 100, 20, PlatformType::ONE_WAY);

    AddPlatform(690, 320, 160, 26, PlatformType::GROUND);
    AddPlatform(900, 490, 120, 26, PlatformType::GROUND);
    AddPlatform(1140, 170, 48, 280, PlatformType::CLIMBABLE_WALL);
    AddPlatform(1240, 210, 84, 20, PlatformType::ONE_WAY);
    AddPlatform(1360, 180, 200, 40, PlatformType::GROUND);

    AddSpike(324, 580, 28, 14, SpikeDirection::UP);
    AddSpike(406, 300, 14, 72, SpikeDirection::LEFT);
    AddSpike(466, 360, 14, 56, SpikeDirection::RIGHT);
    AddSpike(572, 260, 14, 56, SpikeDirection::LEFT);
    AddSpike(572, 456, 14, 56, SpikeDirection::LEFT);
    AddSpike(766, 306, 40, 14, SpikeDirection::UP);
    AddSpike(1126, 300, 14, 96, SpikeDirection::LEFT);
    AddSpike(1422, 166, 36, 14, SpikeDirection::UP);

    AddSpring(938, 474, 44, 16);
    AddCrystal(1040, 275);
}

void Level::LoadLevel3() {
    title = "Trilha 3: o Portal";
    altitudeLabel = "1300m";
    hintText = "Paredes azuis nao permitem agarrar";
    worldBounds = { 0.0f, 0.0f, 1660.0f, 780.0f };
    spawnPoint = { 68.0f, 642.0f };
    goalRect = { 1580.0f, 122.0f, 44.0f, 58.0f };
    skyTop = { 16, 30, 56, 255 };
    skyBottom = { 54, 92, 126, 255 };
    accentColor = { 132, 224, 240, 255 };

    AddPlatform(0, 700, 190, 80, PlatformType::GROUND);
    AddPlatform(244, 648, 166, 26, PlatformType::GROUND);

    AddPlatform(390, 260, 44, 260, PlatformType::ICE_WALL);
    AddPlatform(440, 620, 100, 26, PlatformType::GROUND);
    AddPlatform(550, 220, 44, 380, PlatformType::ICE_WALL);

    AddPlatform(660, 270, 160, 26, PlatformType::GROUND);
    AddPlatform(880, 440, 120, 22, PlatformType::ONE_WAY);
    AddPlatform(1090, 180, 50, 360, PlatformType::CLIMBABLE_WALL);
    AddPlatform(1260, 210, 44, 190, PlatformType::ICE_WALL);
    AddPlatform(1444, 180, 216, 40, PlatformType::GROUND);

    AddSpike(318, 634, 28, 14, SpikeDirection::UP);
    AddSpike(536, 400, 14, 56, SpikeDirection::LEFT);
    AddSpike(718, 256, 44, 14, SpikeDirection::UP);
    AddSpike(1076, 260, 14, 64, SpikeDirection::LEFT);
    AddSpike(1140, 320, 14, 64, SpikeDirection::RIGHT);
    AddSpike(1304, 240, 14, 60, SpikeDirection::RIGHT);
    AddSpike(1492, 166, 34, 14, SpikeDirection::UP);

    AddSpring(469, 604, 42, 16);
    AddSpring(918, 424, 42, 16);

    AddCrystal(492, 235);
    AddCrystal(1010, 210);
    AddCrystal(1195, 190);
    AddCrystal(1374, 148);
}

void Level::LoadLevel4() {
    title = "Trilha 4: Cume do Campus";
    altitudeLabel = "1600m";
    hintText = "Voce ja esta na cidade, corra ate o campus!";
    worldBounds = { 0.0f, 0.0f, 1280.0f, 1240.0f };
    spawnPoint = { 86.0f, 1114.0f };
    goalRect = { 1096.0f, 110.0f, 48.0f, 62.0f };
    skyTop = { 26, 28, 58, 255 };
    skyBottom = { 116, 78, 96, 255 };
    accentColor = { 222, 164, 124, 255 };

    AddPlatform(0, 1170, 240, 70, PlatformType::GROUND);
    AddPlatform(300, 1100, 110, 24, PlatformType::ONE_WAY);

    AddPlatform(540, 820, 48, 280, PlatformType::CLIMBABLE_WALL);
    AddPlatform(700, 680, 48, 260, PlatformType::CLIMBABLE_WALL);
    AddPlatform(804, 740, 216, 28, PlatformType::GROUND);

    AddPlatform(600, 560, 160, 24, PlatformType::ONE_WAY);
    AddPlatform(300, 520, 190, 28, PlatformType::GROUND);
    AddPlatform(130, 240, 48, 280, PlatformType::CLIMBABLE_WALL);

    AddPlatform(260, 260, 120, 24, PlatformType::ONE_WAY);
    AddPlatform(520, 220, 44, 180, PlatformType::ICE_WALL);
    AddPlatform(730, 190, 46, 170, PlatformType::CLIMBABLE_WALL);
    AddPlatform(960, 172, 320, 40, PlatformType::GROUND);

    AddSpike(526, 940, 14, 60, SpikeDirection::LEFT);
    AddSpike(686, 828, 14, 56, SpikeDirection::LEFT);
    AddSpike(748, 700, 14, 56, SpikeDirection::RIGHT);
    AddSpike(908, 726, 32, 14, SpikeDirection::UP);
    AddSpike(378, 506, 44, 14, SpikeDirection::UP);
    AddSpike(178, 360, 14, 60, SpikeDirection::RIGHT);
    AddSpike(506, 280, 14, 56, SpikeDirection::LEFT);
    AddSpike(716, 255, 14, 48, SpikeDirection::LEFT);
    AddSpike(776, 240, 14, 56, SpikeDirection::RIGHT);
    AddSpike(1016, 158, 36, 14, SpikeDirection::UP);

    AddSpring(334, 1084, 42, 16);
    AddSpring(956, 724, 42, 16);
    AddSpring(316, 504, 40, 16);

    AddCrystal(445, 855);
    AddCrystal(815, 535);
    AddCrystal(450, 210);
    AddCrystal(640, 185);
    AddCrystal(865, 150);
}

// Limpa a fase atual e monta a fase pedida.
void Level::Load(int levelIndex) {
    index = std::clamp(levelIndex, 0, TOTAL_LEVELS - 1);
    platforms.clear();
    spikes.clear();
    dashCrystals.clear();
    springs.clear();

    switch (index) {
        case 0:  LoadLevel1(); break;
        case 1:  LoadLevel2(); break;
        case 2:  LoadLevel3(); break;
        default: LoadLevel4(); break;
    }
}

void Level::ResetInteractiveObjects() {
    for (DashCrystal& dc : dashCrystals) {
        dc.respawnTimer = 0.0f;
    }
    for (SpringPad& sp : springs) {
        sp.bounceTimer = 0.0f;
    }
}

void Level::Update(float dt) {
    for (DashCrystal& dc : dashCrystals) {
        if (dc.respawnTimer > 0.0f) {
            dc.respawnTimer = std::max(0.0f, dc.respawnTimer - dt);
        }
    }
    for (SpringPad& sp : springs) {
        if (sp.bounceTimer > 0.0f) {
            sp.bounceTimer = std::max(0.0f, sp.bounceTimer - dt);
        }
    }
}

void Level::DrawAraucaria(float baseX, float baseY, float scale, Color color) const {
    float trunkW = 6.0f * scale;
    float trunkH = 56.0f * scale;
    DrawRectangle(static_cast<int>(baseX - trunkW * 0.5f),
                  static_cast<int>(baseY - trunkH),
                  static_cast<int>(trunkW),
                  static_cast<int>(trunkH),
                  color);

    // Copa tipica em candelabro da araucaria da Serra da Mantiqueira
    float topY = baseY - trunkH;
    DrawRectangle(static_cast<int>(baseX - 24.0f * scale), static_cast<int>(topY - 6.0f * scale),
                  static_cast<int>(48.0f * scale), static_cast<int>(7.0f * scale), color);
    DrawRectangle(static_cast<int>(baseX - 18.0f * scale), static_cast<int>(topY + 6.0f * scale),
                  static_cast<int>(36.0f * scale), static_cast<int>(5.0f * scale), color);
    DrawRectangle(static_cast<int>(baseX - 13.0f * scale), static_cast<int>(topY - 13.0f * scale),
                  static_cast<int>(26.0f * scale), static_cast<int>(6.0f * scale), color);
}

void Level::DrawTrailSign(float x, float groundY) const {
    // Placa simples de trilha serrana indicando subida
    DrawRectangle(static_cast<int>(x - 2.0f), static_cast<int>(groundY - 34.0f), 4, 34, Color{ 98, 68, 46, 255 });
    DrawRectangle(static_cast<int>(x - 14.0f), static_cast<int>(groundY - 36.0f), 28, 12, Color{ 148, 106, 70, 255 });
    DrawTriangle(Vector2{ x + 14.0f, groundY - 36.0f },
                 Vector2{ x + 14.0f, groundY - 24.0f },
                 Vector2{ x + 22.0f, groundY - 30.0f },
                 Color{ 148, 106, 70, 255 });
}

void Level::DrawCampusSummit(float groundY) const {
    // Fachada discreta da faculdade no topo da montanha (torre do relogio e janelas acesas)
    const float bx = 1142.0f;
    const float bw = 124.0f;
    const float bh = 74.0f;
    const float by = groundY - bh;

    // Corpo principal do predio universitario
    DrawRectangle(static_cast<int>(bx), static_cast<int>(by), static_cast<int>(bw), static_cast<int>(bh), Color{ 44, 52, 74, 255 });
    DrawTriangle(Vector2{ bx - 8.0f, by },
                 Vector2{ bx + bw + 8.0f, by },
                 Vector2{ bx + bw * 0.5f, by - 26.0f },
                 Color{ 92, 54, 58, 255 });

    // Torre do relogio
    float tx = bx + bw * 0.5f - 14.0f;
    float ty = by - 52.0f;
    DrawRectangle(static_cast<int>(tx), static_cast<int>(ty), 28, 34, Color{ 52, 62, 86, 255 });
    DrawTriangle(Vector2{ tx - 4.0f, ty },
                 Vector2{ tx + 32.0f, ty },
                 Vector2{ tx + 14.0f, ty - 18.0f },
                 Color{ 92, 54, 58, 255 });
    DrawCircle(static_cast<int>(tx + 14.0f), static_cast<int>(ty + 14.0f), 7.0f, Color{ 244, 224, 174, 255 });
    DrawLine(static_cast<int>(tx + 14.0f), static_cast<int>(ty + 14.0f),
             static_cast<int>(tx + 14.0f), static_cast<int>(ty + 9.0f), Color{ 42, 46, 62, 255 });
    DrawLine(static_cast<int>(tx + 14.0f), static_cast<int>(ty + 14.0f),
             static_cast<int>(tx + 18.0f), static_cast<int>(ty + 14.0f), Color{ 42, 46, 62, 255 });

    // Janelas iluminadas da sala de aula
    Color warmWindow{ 248, 214, 128, 235 };
    for (int row = 0; row < 2; ++row) {
        for (int col = 0; col < 3; ++col) {
            DrawRectangle(static_cast<int>(bx + 14.0f + col * 38.0f),
                          static_cast<int>(by + 14.0f + row * 24.0f),
                          18, 14, warmWindow);
        }
    }

    // Porta de entrada do campus
    DrawRectangle(static_cast<int>(bx + bw * 0.5f - 10.0f), static_cast<int>(groundY - 26.0f), 20, 26, Color{ 118, 78, 52, 255 });
}

void Level::DrawBackground() const {
    DrawRectangleGradientV(0, 0, 1280, 720, skyTop, skyBottom);

    // Luz suave de amanhecer atras da serra
    Color sunGlow = (index == TOTAL_LEVELS - 1) ? Color{ 244, 168, 118, 55 } : Color{ 168, 198, 232, 30 };
    DrawCircle(1040, 190, 130.0f, sunGlow);

    // Camadas de montanhas da Serra da Mantiqueira
    DrawTriangle(Vector2{ -80.0f, 720.0f }, Vector2{ 560.0f, 720.0f }, Vector2{ 210.0f, 290.0f }, Color{ 22, 34, 62, 165 });
    DrawTriangle(Vector2{ 340.0f, 720.0f }, Vector2{ 1100.0f, 720.0f }, Vector2{ 720.0f, 240.0f }, Color{ 26, 40, 70, 180 });
    DrawTriangle(Vector2{ 740.0f, 720.0f }, Vector2{ 1380.0f, 720.0f }, Vector2{ 1090.0f, 195.0f }, Color{ 20, 32, 58, 200 });

    // Araucarias sutis ao longo da serra
    Color treeFar{ 18, 30, 50, 160 };
    DrawAraucaria(140.0f, 650.0f, 1.0f, treeFar);
    DrawAraucaria(260.0f, 670.0f, 0.8f, treeFar);
    DrawAraucaria(960.0f, 640.0f, 1.1f, treeFar);
    DrawAraucaria(1160.0f, 665.0f, 0.85f, treeFar);
}

void Level::DrawWorld() const {
    // Placa de trilha apoiada exatamente na plataforma inicial
    if (!platforms.empty()) {
        DrawTrailSign(spawnPoint.x + 56.0f, platforms[0].GetRect().y);
    }

    // No ultimo trecho, desenha a faculdade no topo antes das plataformas e da bandeira
    if (index == TOTAL_LEVELS - 1) {
        DrawCampusSummit(172.0f);
    }

    for (const Platform& plat : platforms) {
        plat.Draw(accentColor);
    }

    for (const Spike& sp : spikes) {
        sp.Draw();
    }

    for (const SpringPad& sp : springs) {
        float offset = (sp.bounceTimer > 0.0f) ? 5.0f : 0.0f;
        DrawRectangle(static_cast<int>(sp.rect.x + 8), static_cast<int>(sp.rect.y + 4),
                      static_cast<int>(sp.rect.width - 16), static_cast<int>(sp.rect.height - 4),
                      Color{ 180, 195, 215, 255 });
        DrawRectangle(static_cast<int>(sp.rect.x), static_cast<int>(sp.rect.y + offset),
                      static_cast<int>(sp.rect.width), 7, Color{ 230, 68, 92, 255 });
    }

    for (const DashCrystal& dc : dashCrystals) {
        if (dc.IsActive()) {
            Vector2 c = dc.position;
            DrawTriangle(Vector2{ c.x, c.y - dc.radius },
                         Vector2{ c.x - dc.radius * 0.75f, c.y },
                         Vector2{ c.x + dc.radius * 0.75f, c.y },
                         Color{ 84, 245, 178, 255 });
            DrawTriangle(Vector2{ c.x - dc.radius * 0.75f, c.y },
                         Vector2{ c.x, c.y + dc.radius },
                         Vector2{ c.x + dc.radius * 0.75f, c.y },
                         Color{ 38, 194, 134, 255 });
        } else {
            DrawCircleLines(static_cast<int>(dc.position.x), static_cast<int>(dc.position.y),
                            dc.radius * 0.8f, Color{ 110, 190, 160, 120 });
        }
    }

    // Marco / bandeira de chegada da trilha
    Vector2 center{ goalRect.x + goalRect.width * 0.5f, goalRect.y + goalRect.height * 0.5f };
    DrawRectangle(static_cast<int>(goalRect.x + 4), static_cast<int>(goalRect.y + goalRect.height - 10),
                  static_cast<int>(goalRect.width - 8), 10, Color{ 195, 210, 235, 255 });
    DrawRectangle(static_cast<int>(center.x - 3), static_cast<int>(goalRect.y),
                  6, static_cast<int>(goalRect.height - 8), WHITE);
    DrawTriangle(Vector2{ center.x + 3.0f, goalRect.y + 4.0f },
                 Vector2{ center.x + 3.0f, goalRect.y + 24.0f },
                 Vector2{ center.x + 34.0f, goalRect.y + 14.0f },
                 Color{ 185, 120, 92, 255 });
}

int Level::GetIndex() const { return index; }
const std::string& Level::GetTitle() const { return title; }
const std::string& Level::GetHintText() const { return hintText; }
const std::string& Level::GetAltitudeLabel() const { return altitudeLabel; }
Vector2 Level::GetSpawnPoint() const { return spawnPoint; }
Rectangle Level::GetGoalRect() const { return goalRect; }
Rectangle Level::GetWorldBounds() const { return worldBounds; }
Color Level::GetAccentColor() const { return accentColor; }
const std::vector<Platform>& Level::GetPlatforms() const { return platforms; }
const std::vector<Spike>& Level::GetSpikes() const { return spikes; }
std::vector<DashCrystal>& Level::GetDashCrystals() { return dashCrystals; }
std::vector<SpringPad>& Level::GetSprings() { return springs; }
