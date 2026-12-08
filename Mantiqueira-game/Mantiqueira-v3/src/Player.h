#pragma once
#include <vector>
#include "Level.h"
#include "raylib.h"

// O personagem do jogo: um quadrado que muda de cor para mostrar se o dash esta disponivel.
class Player {
private:
    static constexpr float WIDTH = 22.0f;   // caixa de colisao
    static constexpr float HEIGHT = 22.0f;
    static constexpr float MAX_STAMINA = 110.0f;
    static constexpr float DEATH_DURATION = 0.5f;

    // Teclas lidas uma unica vez por quadro (ReadInput)
    struct Input {
        float moveX = 0.0f, moveY = 0.0f;
        bool jumpPressed = false, jumpHeld = false;
        bool grabHeld = false, dashPressed = false;
    };
    Input input;

    // --- Fisica ---
    Vector2 pos{};
    Vector2 vel{};
    int facing = 1; // 1 = direita, -1 = esquerda

    // --- Estados ---
    bool grounded = false;
    bool grabbing = false;
    bool dashing = false;
    bool canDash = true;
    bool dying = false;
    bool springLaunching = false;

    // --- Parede ---
    int touchWallDir = 0; // -1 esquerda, 0 nenhuma, 1 direita
    bool touchWallClimbable = false;
    int lastWallDir = 0;
    int wallJumpLockDir = 0;

    // --- Temporizadores (todos contam ate zero) ---
    float coyoteTimer = 0.0f;      // ainda pode pular logo apos sair da borda
    float jumpBufferTimer = 0.0f;  // pulo apertado um pouco antes de tocar o chao
    float wallCoyoteTimer = 0.0f;  // ainda pode fazer wall jump logo apos soltar a parede
    float wallJumpLockTimer = 0.0f;
    float climbHopTimer = 0.0f;
    float dashTimer = 0.0f;
    float dashCooldown = 0.0f;
    float deathTimer = 0.0f;
    float stamina = MAX_STAMINA;

    // --- Passos do Update (cada um faz uma coisa so) ---
    void ReadInput();
    void UpdateTimers(float dt);
    void StartDash();
    void UpdateDash(float dt, const std::vector<Platform>& platforms);
    bool UpdateClimb(const std::vector<Platform>& platforms, float dt);
    void UpdateRunAndFall(float dt);
    void HandleJump();
    bool CheckInteractions(Level& level);

    // --- Colisao ---
    void DetectWall(const std::vector<Platform>& platforms);
    void MoveX(float dx, const std::vector<Platform>& platforms);
    void MoveY(float dy, const std::vector<Platform>& platforms);
    bool OverlapsSolid(Rectangle r, const std::vector<Platform>& platforms) const;

    Color GetBodyColor() const;

public:
    void Spawn(Vector2 feetPosition);
    void SetFacing(int dir) { facing = (dir >= 0) ? 1 : -1; }
    bool Update(float dt, Level& level, bool& outReachedGoal); // retorna true se morreu agora
    void Draw() const;

    Vector2 GetCenter() const { return { pos.x + WIDTH * 0.5f, pos.y + HEIGHT * 0.5f }; }
    Rectangle GetRect() const { return { pos.x, pos.y, WIDTH, HEIGHT }; }
    bool CanDash() const { return canDash; }
    float GetStamina() const { return stamina; }
    float GetMaxStamina() const { return MAX_STAMINA; }
};
