#include "inven.h"
#include <SDL2/SDL.h>
#include <iostream>

// Call this from your game loop only when inventory is open.
// Returns true if inventory should stay open.
bool invent::update(SDL_Renderer* renderer, const SDL_Event& e) {
    if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_q)
        return false; // close
    return true;
}

void invent::draw(SDL_Renderer* renderer) {
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND); // enable alpha!
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 200);
    SDL_Rect box{200, 200, 600, 600};
    SDL_RenderFillRect(renderer, &box);
}