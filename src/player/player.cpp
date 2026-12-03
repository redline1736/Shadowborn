#include "player.h"
#include <SDL2/SDL_image.h>
#include <iostream>
#include <algorithm>

// =============================================================================
// Construction / destruction
// =============================================================================
Player::Player() {
    rect = { int(x), int(y), int(w), int(h) };
}

Player::~Player() {
    if (texture) SDL_DestroyTexture(texture);
}

// =============================================================================
// Asset loading
// =============================================================================
bool Player::load(SDL_Renderer* r, const char* path) {
    SDL_Surface* s = IMG_Load(path);
    if (!s) {
        std::cout << "IMG_Load error: " << IMG_GetError() << "\n";
        return false;
    }
    texture = SDL_CreateTextureFromSurface(r, s);
    SDL_FreeSurface(s);
    if (!texture) return false;

    // Enable alpha blending so transparent PNG backgrounds render correctly
    SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);
    return true;
}

// =============================================================================
// Update — movement, jump, equip
// =============================================================================
void Player::update(float dt, const Uint8* keys) {

    // -------------------------------------------------------------------------
    // 1) HORIZONTAL — acceleration + friction + speed cap
    // -------------------------------------------------------------------------
    bool left  = keys[SDL_SCANCODE_LEFT];
    bool right = keys[SDL_SCANCODE_RIGHT];

    if (left && !right) {
        velX -= accel * dt;
        facingRight = false;
    } else if (right && !left) {
        velX += accel * dt;
        facingRight = true;
    } else {
        // no input -> decelerate toward zero
        if (velX > 0.f)      velX = std::max(0.f, velX - friction * dt);
        else if (velX < 0.f) velX = std::min(0.f, velX + friction * dt);
    }
    velX = std::clamp(velX, -maxSpeed, maxSpeed);

    // -------------------------------------------------------------------------
    // 2) JUMP — edge detection, buffer, coyote time
    // -------------------------------------------------------------------------
    bool jumpPressed = keys[SDL_SCANCODE_SPACE] && !jumpHeld;
    jumpHeld = keys[SDL_SCANCODE_SPACE];

    if (jumpPressed) jumpBufferTimer = JUMP_BUFFER_TIME;
    else             jumpBufferTimer -= dt;

    if (onGround) coyoteTimer = COYOTE_TIME;
    else          coyoteTimer -= dt;

    if (jumpBufferTimer > 0.f && coyoteTimer > 0.f) {
        velY = jumpForce;
        onGround = false;
        coyoteTimer = 0.f;
        jumpBufferTimer = 0.f;
    }

    // -------------------------------------------------------------------------
    // 3) GRAVITY — variable jump height + terminal velocity
    // -------------------------------------------------------------------------
    velY += gravity * dt;

    // Releasing SPACE while rising cuts the jump short
    if (!keys[SDL_SCANCODE_SPACE] && velY < 0.f)
        velY += gravity * dt * 2.f;

    if (velY > maxFallSpeed) velY = maxFallSpeed;

    // -------------------------------------------------------------------------
    // 4) MOVE IN FLOAT SPACE — no int() truncation
    // -------------------------------------------------------------------------
    x += velX * dt;
    y += velY * dt;

    // Sync the int rect used for collision/drawing
    rect.x = int(x);
    rect.y = int(y);

    // -------------------------------------------------------------------------
    // 5) EQUIP — toggle on E press (not hold)
    // -------------------------------------------------------------------------
    bool equipPressed = keys[SDL_SCANCODE_E] && !equipHeld;
    equipHeld = keys[SDL_SCANCODE_E];

    if (equipPressed && weapon) {
        weapon->equip = !weapon->equip;
        if (!weapon->equip) {
            // reset stale hitbox when unequipped
            weapon->rect.x = 0;
            weapon->rect.y = 0;
        }
    }

    // Weapon follows player, flips with facing direction
    if (weapon && weapon->equip) {
        weapon->rect.x = facingRight
            ? rect.x + rect.w - 8
            : rect.x - weapon->rect.w + 8;
        weapon->rect.y = rect.y + 20;
    }
}

// =============================================================================
// Collision — AABB resolution on both axes + ground probe
// =============================================================================
void Player::collide(const std::vector<Platform>& plats,
                     const std::vector<Wall>& walls) {

    onGround = false;

    auto resolve = [&](const SDL_Rect& r) {
        if (!AABB(rect, r)) return;

        // Overlap on each axis
        int overlapX = std::min(rect.x + rect.w, r.x + r.w) - std::max(rect.x, r.x);
        int overlapY = std::min(rect.y + rect.h, r.y + r.h) - std::max(rect.y, r.y);

        // Resolve along the smaller overlap (standard AABB)
        if (overlapX < overlapY) {
            if (velX > 0.f)      rect.x = r.x - rect.w;
            else if (velX < 0.f) rect.x = r.x + r.w;
            velX = 0.f;
        } else {
            if (velY > 0.f) {
                rect.y = r.y - rect.h;
                velY = 0.f;
                onGround = true;
            } else if (velY < 0.f) {
                rect.y = r.y + r.h;
                velY = 0.f;
            }
        }
    };

    for (auto& p : plats) resolve(p.rect);
    for (auto& w : walls) resolve(w.rect);

    // -------------------------------------------------------------------------
    // Ground probe: if the player is resting exactly on top of something,
    // AABB might not overlap anymore. Probe 2px below to keep onGround stable
    // so you can jump while standing still.
    // -------------------------------------------------------------------------
    if (!onGround) {
        SDL_Rect probe = { rect.x, rect.y + rect.h, rect.w, 2 };
        auto touch = [&](const SDL_Rect& r) {
            if (AABB(probe, r)) onGround = true;
        };
        for (auto& p : plats) touch(p.rect);
        for (auto& w : walls) touch(w.rect);
    }

    // Write corrected values back to the float position
    x = float(rect.x);
    y = float(rect.y);
}

// =============================================================================
// Draw — flips horizontally based on facing direction
// =============================================================================
void Player::draw(SDL_Renderer* r, int angle) {
    if (!texture) return;

    SDL_Point c{ rect.w / 2, rect.h / 2 };
    SDL_RenderCopyEx(
        r,
        texture,
        nullptr,
        &rect,
        angle,
        &c,
        facingRight ? SDL_FLIP_NONE : SDL_FLIP_HORIZONTAL
    );
}