#pragma once
#include <SDL2/SDL.h>
#include <vector>
#include "../game/game.h"
#include "../collision.h"

class BlobEnemy {
public:
    SDL_Rect rect;
    SDL_Texture* texture = nullptr;

    bool alive = true;
    float speed = 80.0f;
    float velX = 0;
    float velY = 0;
    float gravity = 800.0f;
    bool onGround = false;

    BlobEnemy(int x, int y, int w, int h);
    ~BlobEnemy();

    bool loadTexture(SDL_Renderer* renderer, const char* path);
    void draw(SDL_Renderer* renderer, int angle = 0);
    void update(float dt, const SDL_Rect& playerRect);

    void collide(const std::vector<Platform>& plats,
                 const std::vector<Wall>& walls);

    bool checkCollision(const SDL_Rect& weaponRect);
};
