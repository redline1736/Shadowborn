// weapons.h — add angle tracking
#pragma once
#include <SDL2/SDL.h>

class Weapon {
public:
    SDL_Rect rect;
    SDL_Texture* texture = nullptr;
    bool equip = false;

    Weapon();
    ~Weapon();

    bool load(SDL_Renderer* r, const char* path);
    void draw(SDL_Renderer* r, int angle = 0);
};