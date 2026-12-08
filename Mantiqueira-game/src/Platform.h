#pragma once
#include "raylib.h"

enum class PlatformType {
    GROUND,
    CLIMBABLE_WALL,
    ICE_WALL,
    ONE_WAY
};

class Platform {
private:
    Rectangle rect{};
    PlatformType type = PlatformType::GROUND;

public:
    Platform() = default;
    Platform(Rectangle bounds, PlatformType platformType);

    Rectangle GetRect() const;
    PlatformType GetType() const;

    bool IsSolid() const;
    bool IsOneWay() const;
    bool IsClimbable() const;

    void Draw(Color accentColor) const;
};
