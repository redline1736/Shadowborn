#include "menu.h"
#include <SDL2/SDL_image.h>
#include <iostream>
#include <thread>
#include <chrono>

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

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_Rect r = { 0, 0, 1000, 1000 };
    SDL_RenderCopy(renderer, menuTexture, nullptr, &r);
    SDL_RenderPresent(renderer);

    std::this_thread::sleep_for(std::chrono::seconds(5));

    SDL_DestroyTexture(menuTexture);
    return "menu";
}
