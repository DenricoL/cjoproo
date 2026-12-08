#include "Player.h"
#include <algorithm>
#include <cmath>

namespace {
// ---------- Constantes de fisica (px, px/s e px/s^2) ----------
constexpr float GRAVITY = 1520.0f;
constexpr float MAX_FALL_SPEED = 560.0f;
constexpr float WALL_SLIDE_SPEED = 115.0f;
constexpr float ICE_SLIDE_SPEED = 240.0f;

constexpr float MAX_RUN_SPEED = 265.0f;
constexpr float GROUND_ACCEL = 2200.0f;
constexpr float GROUND_DECEL = 2500.0f;
constexpr float AIR_ACCEL = 1600.0f;
constexpr float AIR_DECEL = 1050.0f;

constexpr float JUMP_SPEED = -525.0f; // negativo = para cima
constexpr float WALL_JUMP_X = 295.0f;
constexpr float WALL_JUMP_Y = -500.0f;
constexpr float CLIMB_JUMP_Y = -470.0f;
constexpr float SPRING_JUMP_Y = -860.0f;

constexpr float CLIMB_UP_SPEED = 145.0f;
constexpr float CLIMB_DOWN_SPEED = 185.0f;
constexpr float STAMINA_HOLD_DRAIN = 10.0f;
constexpr float STAMINA_CLIMB_DRAIN = 40.0f;
constexpr float STAMINA_JUMP_COST = 27.5f;

constexpr float DASH_SPEED = 660.0f;
constexpr float DASH_DURATION = 0.16f;
constexpr float DASH_COOLDOWN = 0.18f;

// ---------- Cores do personagem ----------
constexpr Color COLOR_DASH{ 185, 120, 92, 255 };    // dash disponivel
constexpr Color COLOR_NO_DASH{ 102, 168, 218, 255 }; // dash gasto
constexpr Color OUTLINE{ 4, 0, 0, 255 };
} // namespace

// =====================================================================
//  Inicio
// =====================================================================
void Player::Spawn(Vector2 feetPosition) {
    pos = { feetPosition.x, feetPosition.y - HEIGHT };
    vel = { 0.0f, 0.0f };
    facing = 1;

    grounded = grabbing = dashing = dying = springLaunching = false;
    canDash = true;
    touchWallDir = lastWallDir = wallJumpLockDir = 0;
    touchWallClimbable = false;

    coyoteTimer = jumpBufferTimer = wallCoyoteTimer = wallJumpLockTimer = 0.0f;
    climbHopTimer = dashTimer = dashCooldown = deathTimer = 0.0f;
    stamina = MAX_STAMINA;
    input = Input{};
}

// =====================================================================
//  Update: a cada quadro, na ordem
//   1) timers e teclas  2) decide o que o personagem faz  3) move com colisao
//   4) recarrega no chao  5) interage com objetos da fase
// =====================================================================
bool Player::Update(float dt, Level& level, bool& outReachedGoal) {
    outReachedGoal = false;

    // Morrendo: apenas espera um instante e reaparece no inicio da fase
    if (dying) {
        deathTimer += dt;
        if (deathTimer >= DEATH_DURATION) {
            level.ResetInteractiveObjects();
            Spawn(level.GetSpawnPoint());
        }
        return false;
    }

    const std::vector<Platform>& platforms = level.GetPlatforms();

    UpdateTimers(dt); // primeiro os timers...
    ReadInput();      // ...depois as teclas (que podem reiniciar o jump buffer)

    DetectWall(platforms);
    if (touchWallDir != 0) {
        lastWallDir = touchWallDir;
        wallCoyoteTimer = 0.11f;
    }

    if (input.dashPressed && canDash && dashCooldown <= 0.0f) StartDash();

    if (dashing) {
        UpdateDash(dt, platforms);
    } else {
        // Se nao estiver escalando, corre/cai normalmente
        if (!UpdateClimb(platforms, dt)) UpdateRunAndFall(dt);
        HandleJump();
        MoveX(vel.x * dt, platforms);
        MoveY(vel.y * dt, platforms);
    }

    // Limites horizontais da fase
    const Rectangle bounds = level.GetWorldBounds();
    pos.x = std::clamp(pos.x, bounds.x, bounds.x + bounds.width - WIDTH);

    // Tocar o chao recarrega pulo (coyote), stamina e dash
    if (grounded) {
        springLaunching = false;
        coyoteTimer = 0.10f;
        stamina = MAX_STAMINA;
        if (!canDash && dashCooldown <= 0.05f) canDash = true;
    }

    // Espinhos, queda no vazio, trampolins e cristais
    if (CheckInteractions(level)) {
        dying = true;
        dashing = grabbing = springLaunching = false;
        vel = { 0.0f, 0.0f };
        deathTimer = 0.0f;
        return true;
    }
    outReachedGoal = CheckCollisionRecs(GetRect(), level.GetGoalRect());
    return false;
}

void Player::ReadInput() {
    input = Input{};
    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) input.moveX -= 1.0f;
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) input.moveX += 1.0f;
    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) input.moveY -= 1.0f;
    if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) input.moveY += 1.0f;

    input.jumpPressed = IsKeyPressed(KEY_C) || IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_K);
    input.jumpHeld = IsKeyDown(KEY_C) || IsKeyDown(KEY_SPACE) || IsKeyDown(KEY_K);
    input.grabHeld = IsKeyDown(KEY_Z) || IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_L);
    input.dashPressed = IsKeyPressed(KEY_X) || IsKeyPressed(KEY_J);

    // "Jump buffer": o pulo apertado um instante antes de tocar o chao ainda vale
    if (input.jumpPressed) jumpBufferTimer = 0.12f;
}

void Player::UpdateTimers(float dt) {
    for (float* t : { &coyoteTimer, &jumpBufferTimer, &wallCoyoteTimer, &wallJumpLockTimer,
                      &dashCooldown, &climbHopTimer }) {
        *t = std::max(0.0f, *t - dt);
    }
}

// =====================================================================
//  Dash (8 direcoes)
// =====================================================================
void Player::StartDash() {
    Vector2 dir{ input.moveX, input.moveY };
    if (dir.x == 0.0f && dir.y == 0.0f) {
        dir.x = (float)facing; // sem direcao: dash para onde esta olhando
    } else {
        float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
        dir.x /= len; // normaliza: diagonal nao fica mais rapida
        dir.y /= len;
    }

    canDash = false;
    dashing = true;
    grabbing = false;
    springLaunching = false;
    dashTimer = DASH_DURATION;
    dashCooldown = DASH_COOLDOWN;
    vel = { dir.x * DASH_SPEED, dir.y * DASH_SPEED };
    if (std::fabs(dir.x) > 0.1f) facing = (dir.x > 0.0f) ? 1 : -1;
}

void Player::UpdateDash(float dt, const std::vector<Platform>& platforms) {
    dashTimer -= dt;
    MoveX(vel.x * dt, platforms);
    MoveY(vel.y * dt, platforms);

    if (dashTimer <= 0.0f) { // fim do dash: freia um pouco
        dashing = false;
        vel.x *= 0.55f;
        if (vel.y < 0.0f) vel.y *= 0.48f;
    }
}

// =====================================================================
//  Escalada (segurar Z/Shift/L perto de uma parede escalavel)
//  Retorna true se esta escalando (entao nao corre/cai neste quadro).
// =====================================================================
bool Player::UpdateClimb(const std::vector<Platform>& platforms, float dt) {
    grabbing = input.grabHeld && touchWallDir != 0 && touchWallClimbable &&
               stamina > 0.0f && climbHopTimer <= 0.0f;
    if (!grabbing) return false;

    springLaunching = false;
    facing = touchWallDir;
    vel.x = 0.0f;

    // Subir e segurar gastam stamina; descer e de graca
    if (input.moveY < -0.1f) {
        vel.y = -CLIMB_UP_SPEED;
        stamina -= STAMINA_CLIMB_DRAIN * dt;
    } else if (input.moveY > 0.1f) {
        vel.y = CLIMB_DOWN_SPEED;
    } else {
        vel.y = 0.0f;
        stamina -= STAMINA_HOLD_DRAIN * dt;
    }

    if (stamina <= 0.0f) { // acabou o folego: solta a parede
        stamina = 0.0f;
        grabbing = false;
        return false;
    }

    // Chegou no topo da parede: pequeno impulso para subir na borda
    if (input.moveY < -0.1f) {
        Rectangle above{ pos.x + touchWallDir * (WIDTH + 2.0f), pos.y - 6.0f, 4.0f, 10.0f };
        if (!OverlapsSolid(above, platforms)) {
            vel = { touchWallDir * 145.0f, -290.0f };
            grabbing = false;
            climbHopTimer = 0.18f;
        }
    }
    return true;
}

// =====================================================================
//  Correr, gravidade e deslizar na parede
// =====================================================================
void Player::UpdateRunAndFall(float dt) {
    // Apos um wall jump, a direcao fica travada por um instante
    float dirX = (wallJumpLockTimer > 0.0f) ? (float)wallJumpLockDir : input.moveX;
    float targetVx = dirX * MAX_RUN_SPEED;
    float accel = grounded ? GROUND_ACCEL : AIR_ACCEL;
    float decel = grounded ? GROUND_DECEL : AIR_DECEL;

    if (std::fabs(targetVx) > 0.1f) { // acelera ate a velocidade alvo
        if (vel.x < targetVx) vel.x = std::min(targetVx, vel.x + accel * dt);
        else                  vel.x = std::max(targetVx, vel.x - accel * dt);
        if (wallJumpLockTimer <= 0.0f) facing = (dirX > 0.0f) ? 1 : -1;
    } else {                          // sem tecla: freia ate parar
        if (vel.x > 0.0f) vel.x = std::max(0.0f, vel.x - decel * dt);
        else              vel.x = std::min(0.0f, vel.x + decel * dt);
    }

    if (vel.y >= 0.0f) springLaunching = false;

    // Soltar o pulo no meio do arco faz a gravidade dobrar (pulo curto/longo)
    bool cutJump = !grounded && vel.y < 0.0f && !input.jumpHeld && !springLaunching;
    vel.y += GRAVITY * (cutJump ? 2.1f : 1.0f) * dt;

    // Deslizar devagar na parede se estiver empurrando contra ela
    bool pushingWall = (touchWallDir == 1 && input.moveX > 0.1f) ||
                       (touchWallDir == -1 && input.moveX < -0.1f) ||
                       (input.grabHeld && stamina <= 0.0f);
    if (!grounded && touchWallDir != 0 && vel.y > 0.0f && pushingWall) {
        vel.y = std::min(vel.y, touchWallClimbable ? WALL_SLIDE_SPEED : ICE_SLIDE_SPEED);
    } else {
        vel.y = std::min(vel.y, MAX_FALL_SPEED);
    }
}

// =====================================================================
//  Pulo: chao (com coyote), pulo da escalada e wall jump
// =====================================================================
void Player::HandleJump() {
    if (jumpBufferTimer <= 0.0f) return;

    if (coyoteTimer > 0.0f) { // pulo normal
        vel.y = JUMP_SPEED;
        grounded = false;
        coyoteTimer = 0.0f;
        jumpBufferTimer = 0.0f;
    } else if (grabbing && std::fabs(input.moveX + touchWallDir) > 0.4f && stamina >= 1.0f) {
        vel = { 0.0f, CLIMB_JUMP_Y }; // pulo estando agarrado (gasta stamina)
        grabbing = false;
        climbHopTimer = 0.14f;
        jumpBufferTimer = 0.0f;
        stamina = std::max(0.0f, stamina - STAMINA_JUMP_COST);
    } else if (wallCoyoteTimer > 0.0f && lastWallDir != 0) { // wall jump: sai da parede
        int away = -lastWallDir;
        vel = { away * WALL_JUMP_X, WALL_JUMP_Y };
        facing = away;
        grabbing = false;
        wallCoyoteTimer = 0.0f;
        jumpBufferTimer = 0.0f;
        wallJumpLockTimer = 0.14f;
        wallJumpLockDir = away;
    }
}

// =====================================================================
//  Colisao com plataformas (um eixo por vez)
// =====================================================================
bool Player::OverlapsSolid(Rectangle r, const std::vector<Platform>& platforms) const {
    for (const Platform& p : platforms) {
        if (p.IsSolid() && CheckCollisionRecs(r, p.GetRect())) return true;
    }
    return false;
}

void Player::MoveX(float dx, const std::vector<Platform>& platforms) {
    pos.x += dx;
    for (const Platform& p : platforms) {
        Rectangle wall = p.GetRect();
        if (!p.IsSolid() || !CheckCollisionRecs(GetRect(), wall)) continue;
        // Empurra o jogador para fora, para o lado de onde ele veio
        pos.x = (dx > 0.0f) ? wall.x - WIDTH : wall.x + wall.width;
        vel.x = 0.0f;
    }
}

void Player::MoveY(float dy, const std::vector<Platform>& platforms) {
    float prevBottom = pos.y + HEIGHT;
    pos.y += dy;
    grounded = false;

    for (const Platform& p : platforms) {
        Rectangle r = p.GetRect();
        if (!CheckCollisionRecs(GetRect(), r)) continue;

        if (p.IsOneWay()) {
            // Plataforma de madeira: so segura quem vem de cima
            if (dy >= 0.0f && prevBottom <= r.y + 4.0f) {
                pos.y = r.y - HEIGHT;
                vel.y = 0.0f;
                grounded = true;
            }
            continue;
        }
        if (dy > 0.0f) {        // caindo: pousa
            pos.y = r.y - HEIGHT;
            grounded = true;
            vel.y = 0.0f;
        } else if (dy < 0.0f) { // subindo: bate a cabeca
            pos.y = r.y + r.height;
            vel.y = 0.0f;
        }
    }
}

// Sensores finos nas laterais para saber se ha parede encostada
void Player::DetectWall(const std::vector<Platform>& platforms) {
    touchWallDir = 0;
    touchWallClimbable = false;

    Rectangle right{ pos.x + WIDTH, pos.y + 4.0f, 3.0f, HEIGHT - 8.0f };
    Rectangle left{ pos.x - 3.0f, pos.y + 4.0f, 3.0f, HEIGHT - 8.0f };

    for (const Platform& p : platforms) {
        if (!p.IsSolid()) continue;
        if (CheckCollisionRecs(right, p.GetRect())) {
            touchWallDir = 1;
            touchWallClimbable = p.IsClimbable();
            return;
        }
        if (CheckCollisionRecs(left, p.GetRect())) {
            touchWallDir = -1;
            touchWallClimbable = p.IsClimbable();
            return;
        }
    }
}

// =====================================================================
//  Objetos da fase: trampolim, cristal, espinho, vazio
//  Retorna true se o jogador morreu.
// =====================================================================
bool Player::CheckInteractions(Level& level) {
    Rectangle me = GetRect();

    for (SpringPad& sp : level.GetSprings()) {
        if (!CheckCollisionRecs(me, sp.rect)) continue;
        vel.y = SPRING_JUMP_Y;
        dashing = grabbing = grounded = false;
        springLaunching = true;
        canDash = true;
        stamina = MAX_STAMINA;
        sp.bounceTimer = 0.22f;
    }

    Vector2 c = GetCenter();
    for (DashCrystal& dc : level.GetDashCrystals()) {
        float dx = c.x - dc.position.x;
        float dy = c.y - dc.position.y;
        float reach = dc.radius + 13.0f;
        if (!dc.IsActive() || dx * dx + dy * dy > reach * reach) continue;
        dc.respawnTimer = 2.4f; // o cristal reaparece depois
        canDash = true;
        dashCooldown = 0.0f;
        stamina = MAX_STAMINA;
    }

    for (const Spike& sp : level.GetSpikes()) {
        if (CheckCollisionRecs(me, sp.GetHurtbox())) return true;
    }
    return pos.y > level.GetWorldBounds().y + level.GetWorldBounds().height + 36.0f;
}

// =====================================================================
//  Desenho: o personagem e um quadrado
// =====================================================================

// A cor mostra se ha dash; pisca em branco quando a stamina esta acabando
Color Player::GetBodyColor() const {
    bool lowStamina = grabbing && stamina < 28.0f;
    if (lowStamina && (int)(GetTime() * 12.0) % 2 == 0) return WHITE;
    return canDash ? COLOR_DASH : COLOR_NO_DASH;
}

void Player::Draw() const {
    Color color = GetBodyColor();

    if (dying) { // morte: 8 pedacinhos se afastam do centro e somem
        float t = std::clamp(deathTimer / DEATH_DURATION, 0.0f, 1.0f);
        Vector2 c = GetCenter();
        for (int i = 0; i < 8; i++) {
            float angle = i * 0.785398f + t * 3.0f; // 45 graus entre os pedacos
            float r = 8.0f + t * 70.0f;
            DrawRectangle((int)(c.x + std::cos(angle) * r) - 4, (int)(c.y + std::sin(angle) * r) - 4,
                          8, 8, Fade(color, 1.0f - t));
        }
        return;
    }

    DrawRectangleRec(GetRect(), color);
    DrawRectangleLinesEx(GetRect(), 2.0f, OUTLINE);
}
