#pragma once
#include <SDL2/SDL.h>
#include <vector>
#include "../collision.h"
#include "../game/game.h"
#include "../weapons/weapons.h"

class Player {
public:
    // ---- Rendering rect (ints, synced from float position each frame) ----
    SDL_Rect rect;
    SDL_Texture* texture = nullptr;

    // ---- Authoritative float position ----
    float x = 100.f;
    float y = 500.f;
    float w = 64.f;
    float h = 64.f;

    // ---- Velocity ----
    float velX = 0.f;
    float velY = 0.f;

    // ---- Movement tuning ----
    float accel         = 1500.f;   // horizontal acceleration (px/s^2)
    float friction      = 1800.f;   // horizontal deceleration (px/s^2)
    float maxSpeed      = 200.f;    // horizontal speed cap (px/s)
    float gravity       = 1600.f;   // downward accel (px/s^2)
    float jumpForce     = -620.f;   // upward impulse on jump (px/s)
    float maxFallSpeed  = 1200.f;   // terminal velocity (px/s)

    // ---- Ground / jump state ----
    bool onGround = false;
    bool jumpHeld = false;

    // Coyote time: you can still jump for a short window after leaving ground
    float coyoteTimer = 0.f;
    // Jump buffer: pressing jump just before landing still triggers on land
    float jumpBufferTimer = 0.f;
    const float COYOTE_TIME      = 0.10f;  // seconds
    const float JUMP_BUFFER_TIME = 0.10f;  // seconds

    // ---- Weapon / equip state ----
    Weapon* weapon = nullptr;
    bool equipHeld = false;
    bool facingRight = true;

    // ---- Lifecycle ----
    Player();
    ~Player();

    bool load(SDL_Renderer* r, const char* path);

    // ---- Per-frame ----
    void update(float dt, const Uint8* keys);
    void collide(const std::vector<Platform>& plats,
                 const std::vector<Wall>& walls);
    void draw(SDL_Renderer* r, int angle = 0);
};