#include "blob.h"
#include <SDL2/SDL_image.h>
#include <cmath>
#include <iostream>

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

    int dx = playerRect.x - rect.x;
    int dy = playerRect.y - rect.y;
    float len = std::sqrt(dx * dx + dy * dy);

    if (len > 2.0f) {
        rect.x += int((dx / len) * speed * dt);
        rect.y += int((dy / len) * speed * dt);
    }

    if (!onGround)
        velY += gravity * dt;

    rect.y += int(velY * dt);
}

void BlobEnemy::collide(const std::vector<Platform>& plats,
                        const std::vector<Wall>& walls) {

    onGround = false;

    auto resolve = [&](const SDL_Rect& r) {
        if (AABB(rect, r) && velY > 0 && rect.y + rect.h <= r.y + 20) {
            rect.y = r.y - rect.h;
            velY = 0;
            onGround = true;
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
