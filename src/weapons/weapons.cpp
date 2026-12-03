// weapons.cpp — unchanged except: guard draw
#include "weapons.h"
#include <SDL2/SDL_image.h>
#include <iostream>

Weapon::Weapon() {
    rect = { 0, 0, 64, 64 };
}

Weapon::~Weapon() {
    if (texture) SDL_DestroyTexture(texture);
}

bool Weapon::load(SDL_Renderer* r, const char* path) {
    SDL_Surface* s = IMG_Load(path);
    if (!s) {
        std::cout << "IMG_Load error: " << IMG_GetError() << "\n";
        return false;
    }
    texture = SDL_CreateTextureFromSurface(r, s);
    SDL_FreeSurface(s);
    return texture != nullptr;
}

void Weapon::draw(SDL_Renderer* r, int angle) {
    if (!equip || !texture) return;
    SDL_Point c{ rect.w / 2, rect.h / 2 };
    SDL_RenderCopyEx(r, texture, nullptr, &rect, angle, &c, SDL_FLIP_NONE);
}