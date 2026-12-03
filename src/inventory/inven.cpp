#include "inven.h"
#include <SDL2/SDL.h>
#include <iostream>

std::string invent::inven(SDL_Renderer* renderer) {

    SDL_Event e;
    bool open = true;

    while (open) {

        while (SDL_PollEvent(&e)) {

            /// close inventory with Q
            if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_q) {
                open = false;
            }

            if (e.type == SDL_QUIT) {
                open = false;
            }
        }

        // draw inventory overlay
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 200); // transparent black
        SDL_Rect box{200, 200, 600, 600};
        SDL_RenderFillRect(renderer, &box);

        SDL_RenderPresent(renderer);
    }

    return "Closed";
}
