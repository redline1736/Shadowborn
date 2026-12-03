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

    float velX = 0.f;
    float velY = 0.f;
    float speed = 200.f;
    float gravity = 800.f;
    float jumpForce = -450.f;

    bool onGround = false;
    bool wasOnGround = false;
    bool jumpHeld = false;
    Weapon* weapon = nullptr;
    bool facingRight = true;

    // Jump feel
    float coyoteTimer = 0.f;        // time since left ground
    float jumpBufferTimer = 0.f;    // time since jump pressed
    const float COYOTE_TIME = 0.1f;
    const float JUMP_BUFFER_TIME = 0.1f;

    // Equip state
    bool equipHeld = false;

    Player();
    ~Player();

    bool load(SDL_Renderer* r, const char* path);
    void update(float dt, const Uint8* keys);
    void collide(const std::vector<Platform>& plats,
                 const std::vector<Wall>& walls);
    void draw(SDL_Renderer* r, int angle = 0);
};