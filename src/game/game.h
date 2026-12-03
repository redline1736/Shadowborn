#pragma once
#include <SDL2/SDL.h>
#include <string>

struct Platform {
    SDL_Rect rect;
};

struct Wall {
    SDL_Rect rect;
};

class Game {
public:
    std::string scene1(SDL_Renderer* renderer);
    std::string scene2(SDL_Renderer* renderer);
};
