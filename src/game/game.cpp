#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <iostream>
#include <vector>
#include <algorithm>
#include "game.h"
#include "../player/player.h"
#include "../blob/blob.h"
#include "../weapons/weapons.h"

static float clampDt(Uint32 ms) {
    float dt = ms / 1000.0f;
    return std::min(dt, 0.05f); // cap at 50ms to prevent tunneling
}

std::string Game::scene1(SDL_Renderer* renderer) {
    std::string sceneReturn = "No";

    Player player;
    if (!player.load(renderer, "assets/char/knight/knight.png"))
        return "Player asset load error";

    std::vector<Platform> platforms = {
        {{200, 750, 200, 30}},
        {{500, 650, 150, 30}},
        {{100, 550, 150, 30}}
    };
    std::vector<Wall> walls = {
        {{0, 999, 1000, 1}},
        {{0, 0, 1000, 1}}
    };

    Weapon weap;
    if (!weap.load(renderer, "assets/weap/sword.png"))
        return "Weapon load error";
    player.weapon = &weap;

    SDL_Event event;
    Uint32 lastTime = SDL_GetTicks();
    bool running = true;

    while (running) {
        Uint32 now = SDL_GetTicks();
        float dt = clampDt(now - lastTime);
        lastTime = now;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
        }

        const Uint8* keys = SDL_GetKeyboardState(NULL);
        player.update(dt, keys);
        player.collide(platforms, walls);

        if (player.rect.x > 980) { sceneReturn = "New"; running = false; }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer, 129, 69, 19, 255);
        for (auto& p : platforms) SDL_RenderFillRect(renderer, &p.rect);

        player.draw(renderer);
        weap.draw(renderer, player.facingRight ? 90 : 270); // draw weapon after player

        SDL_RenderPresent(renderer);
    }
    return sceneReturn;
}

std::string Game::scene2(SDL_Renderer* renderer) {
    std::string sceneReturn = "No";

    Player player;
    if (!player.load(renderer, "assets/char/knight/player.png"))
        return "Player load error";

    Weapon weap;
    if (!weap.load(renderer, "assets/weap/sword.png"))
        return "Weapon load error";
    player.weapon = &weap;

    std::vector<Platform> platforms = {
        {{200, 750, 200, 30}},
        {{500, 650, 150, 30}},
        {{100, 550, 150, 30}}
    };
    std::vector<Wall> walls = {
        {{0, 999, 1000, 1}},
        {{0, 0, 1000, 1}}
    };

    std::vector<BlobEnemy> enemies = {
        {700, 900, 64, 64},
        {900, 900, 64, 64},
        {1100, 900, 64, 64}
    };
    for (auto& e : enemies)
        if (!e.loadTexture(renderer, "assets/char/enemy/blob.png"))
            return "Enemy texture error";

    SDL_Event event;
    Uint32 lastTime = SDL_GetTicks();
    bool running = true;

    while (running) {
        Uint32 now = SDL_GetTicks();
        float dt = clampDt(now - lastTime);
        lastTime = now;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
        }

        const Uint8* keys = SDL_GetKeyboardState(NULL);
        player.update(dt, keys);
        player.collide(platforms, walls);

        for (auto& e : enemies) {
            e.update(dt, player.rect);
            e.collide(platforms, walls);
        }

        // Weapon hit — ONLY when equipped
        if (weap.equip) {
            for (int i = (int)enemies.size() - 1; i >= 0; --i) {
                if (enemies[i].checkCollision(weap.rect)) {
                    enemies.erase(enemies.begin() + i);
                }
            }
        }

        if (player.rect.x > 980) { sceneReturn = "New"; running = false; }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        SDL_SetRenderDrawColor(renderer, 129, 69, 19, 255);
        for (auto& p : platforms) SDL_RenderFillRect(renderer, &p.rect);

        for (auto& e : enemies) e.draw(renderer);
        player.draw(renderer);
        weap.draw(renderer, player.facingRight ? 90 : 270); // after player

        SDL_RenderPresent(renderer);
    }
    return sceneReturn;
}