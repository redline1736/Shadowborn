#include "blob.h"
#include <SDL2/SDL_image.h>
#include <cmath>
#include <iostream>
#include <algorithm>

BlobEnemy::BlobEnemy(int x, int y, int w, int h) {
    rect = { x, y, w, h };
}

BlobEnemy::~BlobEnemy() {
    if (texture) SDL_DestroyTexture(texture);
}

bool BlobEnemy::loadTexture(SDL_Renderer* renderer, const char* path) {
    SDL_Surface* surf = IMG_Load(path);
    if (!surf) {
        std::cout << "Enemy IMG_Load error: " << IMG_GetError() << "\n";
        return false;
    }
    texture = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_FreeSurface(surf);
    return texture != nullptr;
}

void BlobEnemy::draw(SDL_Renderer* renderer, int angle) {
    if (!alive || !texture) return;
    SDL_Point c{ rect.w / 2, rect.h / 2 };
    SDL_RenderCopyEx(renderer, texture, nullptr, &rect, angle, &c, SDL_FLIP_NONE);
}

void BlobEnemy::update(float dt, const SDL_Rect& playerRect) {
    if (!alive) return;

    // Horizontal chase only (no direct vertical movement)
    int dx = (playerRect.x + playerRect.w / 2) - (rect.x + rect.w / 2);
    if (std::abs(dx) > 2) {
        velX = (dx > 0 ? speed : -speed);
    } else {
        velX = 0;
    }
    rect.x += int(velX * dt);

    // Gravity
    velY += gravity * dt;
    rect.y += int(velY * dt);
}

void BlobEnemy::collide(const std::vector<Platform>& plats,
                        const std::vector<Wall>& walls) {
    onGround = false;

    auto resolve = [&](const SDL_Rect& r) {
        if (!AABB(rect, r)) return;

        int overlapX = std::min(rect.x + rect.w, r.x + r.w) - std::max(rect.x, r.x);
        int overlapY = std::min(rect.y + rect.h, r.y + r.h) - std::max(rect.y, r.y);

        if (overlapX < overlapY) {
            if (velX > 0) rect.x = r.x - rect.w;
            else if (velX < 0) rect.x = r.x + r.w;
            velX = 0;
        } else {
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

bool BlobEnemy::checkCollision(const SDL_Rect& weaponRect) {
    if (AABB(rect, weaponRect)) {
        alive = false;
        return true;
    }
    return false;
}