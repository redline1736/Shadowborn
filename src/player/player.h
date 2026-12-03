#pragma once
#include <SDL2/SDL.h>
#include <vector>
#include "../collision.h"
#include "../game/game.h"
#include "../weapons/weapons.h"

class Player {
public:
    SDL_Rect rect;
    SDL_Texture* texture = nullptr;

    float velX = 0;
    float velY = 0;
    float speed = 200.f;
    float gravity = 800.f;
    float jumpForce = -450.f;  // upward velocity


    bool onGround = false;
    Weapon* weapon = nullptr;

    Player();
    ~Player();

    bool load(SDL_Renderer* r, const char* path);
    void update(float dt, const Uint8* keys);
    void collide(const std::vector<Platform>& plats,
                 const std::vector<Wall>& walls);
    void draw(SDL_Renderer* r, int angle = 0);
};
