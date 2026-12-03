#include "game/game.h"
#include "menu/menu.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <iostream>

int main() {

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cout << "SDL_Init Error: " << SDL_GetError() << "\n";
        return 1;
    }

    IMG_Init(IMG_INIT_PNG);

    SDL_Window* window = SDL_CreateWindow(
        "Platformer",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        1000, 1000, 0
    );

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    std::string menuResult = showMenu(renderer);
    if (menuResult == "exit" || menuResult == "Error 3240") {
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        IMG_Quit();
        SDL_Quit();
        return 0;
    }

    Game game;

    std::string s1 = game.scene1(renderer);
    if (s1 == "New") {
        game.scene2(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
    return 0;
}
// 
// g++ main.cpp game/game.cpp player/player.cpp blob/blob.cpp menu/menu.cpp weapons/weapons.cpp -o game -lSDL2 -lSDL2_image
