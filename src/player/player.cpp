#include "player.h"
#include <SDL2/SDL_image.h>
#include <iostream>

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

    velX = 0;

    // Horizontal movement
    if (keys[SDL_SCANCODE_LEFT])  velX = -speed;
    if (keys[SDL_SCANCODE_RIGHT]) velX = speed;

    rect.x += int(velX * dt);

    // JUMP
    if (keys[SDL_SCANCODE_SPACE] && onGround) {
        velY = jumpForce;     // upward velocity
        onGround = false;
    }

    // Gravity
    velY += gravity * dt;

    // Apply vertical velocity
    rect.y += int(velY * dt);

    // Weapon movement if equipped
    if (keys[SDL_SCANCODE_E] && weapon)
        weapon->equip = true;

    if (weapon && weapon->equip) {
        weapon->rect.x = rect.x + 20;
        weapon->rect.y = rect.y + 20;
    }
}


void Player::collide(const std::vector<Platform>& plats,
                     const std::vector<Wall>& walls) {

    onGround = false;

    auto resolve = [&](const SDL_Rect& r) {
        if (AABB(rect, r)) {

            // Landing on top
            if (velY > 0 && rect.y + rect.h <= r.y + 20) {
                rect.y = r.y - rect.h;
                velY = 0;
                onGround = true;
            }

            // Hitting ceiling (optional)
            else if (velY < 0 && rect.y >= r.y + r.h - 20) {
                rect.y = r.y + r.h;
                velY = 0;
            }
        }
    };

    for (auto& p : plats) resolve(p.rect);
    for (auto& w : walls) resolve(w.rect);
}


void Player::draw(SDL_Renderer* r, int angle) {
    SDL_Point c{ rect.w / 2, rect.h / 2 };
    SDL_RenderCopyEx(r, texture, nullptr, &rect, angle, &c, SDL_FLIP_NONE);
}
