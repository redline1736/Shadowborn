#include "menu.h"
#include <SDL2/SDL_image.h>
#include <iostream>

static SDL_Texture* loadTexture(const char* path, SDL_Renderer* renderer) {
    SDL_Surface* surf = IMG_Load(path);
    if (!surf) return nullptr;
    SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_FreeSurface(surf);
    return tex;
}

std::string showMenu(SDL_Renderer* renderer) {
    SDL_Texture* menuTexture = loadTexture("assets/menu/menu.png", renderer);
    if (!menuTexture) return "Error 3240";

    SDL_Event e;
    Uint32 start = SDL_GetTicks();
    bool running = true;

    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                SDL_DestroyTexture(menuTexture);
                return "exit";
            }
            if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_RETURN) {
                running = false;
            }
        }

        // Auto-continue after 5s, but keep pumping events (no freeze)
        if (SDL_GetTicks() - start > 5000) running = false;

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        SDL_Rect r = { 0, 0, 1000, 1000 };
        SDL_RenderCopy(renderer, menuTexture, nullptr, &r);
        SDL_RenderPresent(renderer);

        SDL_Delay(16); // ~60 FPS, but still responsive
    }

    SDL_DestroyTexture(menuTexture);
    return "menu";
}