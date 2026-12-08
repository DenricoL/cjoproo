#include "Platform.h"
#include <algorithm>

Platform::Platform(Rectangle bounds, PlatformType platformType)
    : rect(bounds), type(platformType) {}

Rectangle Platform::GetRect() const {
    return rect;
}

PlatformType Platform::GetType() const {
    return type;
}

bool Platform::IsSolid() const {
    return type != PlatformType::ONE_WAY;
}

bool Platform::IsOneWay() const {
    return type == PlatformType::ONE_WAY;
}

bool Platform::IsClimbable() const {
    return type == PlatformType::GROUND || type == PlatformType::CLIMBABLE_WALL;
}

void Platform::Draw(Color accentColor) const {
    const int x = static_cast<int>(rect.x);
    const int y = static_cast<int>(rect.y);
    const int w = static_cast<int>(rect.width);
    const int h = static_cast<int>(rect.height);

    if (type == PlatformType::ONE_WAY) {
        // Ponte de madeira de trilha atravessavel por baixo
        DrawRectangle(x, y, w, 8, Color{ 126, 78, 48, 255 });
        DrawRectangle(x, y, w, 3, Color{ 186, 126, 82, 255 });
        DrawRectangleLinesEx(Rectangle{ rect.x, rect.y, rect.width, 8.0f }, 1.0f, Color{ 56, 32, 20, 255 });
        return;
    }

    if (type == PlatformType::ICE_WALL) {
        // Parede de gelo/geada lisa (nao permite agarrar)
        DrawRectangleRec(rect, Color{ 52, 108, 158, 255 });
        DrawRectangle(x + 4, y + 4, std::max(0, w - 8), std::max(0, h - 8), Color{ 82, 156, 212, 255 });
        DrawRectangleLinesEx(rect, 2.0f, Color{ 184, 236, 255, 255 });
        return;
    }

    Color fill = (type == PlatformType::CLIMBABLE_WALL)
        ? Color{ 44, 54, 76, 255 }
        : Color{ 34, 42, 60, 255 };
    DrawRectangleRec(rect, fill);

    // Vegetacao serrana ou geada no topo das plataformas de chao
    if (h >= 16) {
        Color topCap = (type == PlatformType::CLIMBABLE_WALL)
            ? Color{ 184, 204, 224, 255 }
            : Color{ 102, 148, 110, 255 };
        DrawRectangle(x, y, w, 6, topCap);
    }

    // Marcas laterais indicando pontos de apoio em paredes escalaveis
    if (type == PlatformType::CLIMBABLE_WALL) {
        for (int gy = y + 14; gy < y + h - 10; gy += 24) {
            DrawRectangle(x, gy, 5, 8, accentColor);
            DrawRectangle(x + w - 5, gy + 8, 5, 8, accentColor);
        }
    }

    DrawRectangleLinesEx(rect, 2.0f, Color{ 16, 20, 34, 255 });
}
