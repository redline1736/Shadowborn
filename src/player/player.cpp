#include "player.h"
#include <SDL2/SDL_image.h>
#include <iostream>
#include <algorithm>

Player::Player() {
    rect = { 100, 500, 64, 64 };
}

Player::~Player() {
    if (texture) SDL_DestroyTexture(texture);
}

bool Player::load(SDL_Renderer* r, const char* path) {
    SDL_Surface* s = IMG_Load(path);
    if (!s) {
        std::cout << "IMG_Load error: " << IMG_GetError() << "\n";
        return false;
    }
    texture = SDL_CreateTextureFromSurface(r, s);
    SDL_FreeSurface(s);
    return texture != nullptr;
}

void Player::update(float dt, const Uint8* keys) {
    // --- Horizontal movement ---
    velX = 0.f;
    if (keys[SDL_SCANCODE_LEFT])  { velX = -speed; facingRight = false; }
    if (keys[SDL_SCANCODE_RIGHT]) { velX =  speed; facingRight = true;  }
    rect.x += int(velX * dt);

    // --- Jump timers ---
    bool jumpPressed = keys[SDL_SCANCODE_SPACE] && !jumpHeld;
    jumpHeld = keys[SDL_SCANCODE_SPACE];

    if (jumpPressed) jumpBufferTimer = JUMP_BUFFER_TIME;
    else             jumpBufferTimer -= dt;

    if (onGround) coyoteTimer = COYOTE_TIME;
    else          coyoteTimer -= dt;

    // --- Jump ---
    if (jumpBufferTimer > 0.f && coyoteTimer > 0.f) {
        velY = jumpForce;
        onGround = false;
        coyoteTimer = 0.f;
        jumpBufferTimer = 0.f;
    }

    // --- Gravity + variable jump height (release space early = shorter jump) ---
    velY += gravity * dt;
    if (!keys[SDL_SCANCODE_SPACE] && velY < 0.f) {
        velY += gravity * dt * 2.f; // cut jump short
    }
    rect.y += int(velY * dt);

    // --- Equip toggle (edge-detected) ---
    bool equipPressed = keys[SDL_SCANCODE_E] && !equipHeld;
    equipHeld = keys[SDL_SCANCODE_E];
    if (equipPressed && weapon) {
        weapon->equip = !weapon->equip;
        if (!weapon->equip) {
            // reset weapon position when unequipped
            weapon->rect.x = 0;
            weapon->rect.y = 0;
        }
    }

    // --- Weapon follow ---
    if (weapon && weapon->equip) {
        weapon->rect.x = facingRight ? rect.x + rect.w - 8 : rect.x - weapon->rect.w + 8;
        weapon->rect.y = rect.y + 20;
    }
}

void Player::collide(const std::vector<Platform>& plats,
                     const std::vector<Wall>& walls) {
    wasOnGround = onGround;
    onGround = false;

    auto resolve = [&](const SDL_Rect& r) {
        if (!AABB(rect, r)) return;

        // Calculate overlap on both axes
        int overlapX = std::min(rect.x + rect.w, r.x + r.w) - std::max(rect.x, r.x);
        int overlapY = std::min(rect.y + rect.h, r.y + r.h) - std::max(rect.y, r.y);

        // Resolve on the smaller overlap axis (standard AABB resolution)
        if (overlapX < overlapY) {
            // Horizontal collision
            if (velX > 0) rect.x = r.x - rect.w;
            else if (velX < 0) rect.x = r.x + r.w;
            velX = 0;
        } else {
            // Vertical collision
            if (velY > 0) {
                rect.y = r.y - rect.h;
                velY = 0;
                onGround = true;
            } else if (velY < 0) {
                rect.y = r.y + r.h;
                velY = 0;
            }
        }
    };

    for (auto& p : plats) resolve(p.rect);
    for (auto& w : walls) resolve(w.rect);
}

void Player::draw(SDL_Renderer* r, int angle) {
    if (!texture) return;
    SDL_Point c{ rect.w / 2, rect.h / 2 };
    SDL_RenderCopyEx(r, texture, nullptr, &rect, angle, &c,
                     facingRight ? SDL_FLIP_NONE : SDL_FLIP_HORIZONTAL);
}