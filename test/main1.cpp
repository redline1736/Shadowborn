#include "inven.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <iostream>

int main() {

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cout << "SDL_Init Error: " << SDL_GetError() << "\n";
        return 1;
    }

    // Initialize SDL_image (needed for image loading, like PNG files)
    IMG_Init(IMG_INIT_PNG);

    // Create the SDL window
    SDL_Window* window = SDL_CreateWindow(
        "Platformer",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        1000, 1000, 0
    );
    if (!window) {
        std::cout << "SDL_CreateWindow Error: " << SDL_GetError() << "\n";
        return 1;
    }

    // Create the SDL renderer
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        std::cout << "SDL_CreateRenderer Error: " << SDL_GetError() << "\n";
        SDL_DestroyWindow(window);
        IMG_Quit();
        SDL_Quit();
        return 1;
    }

    // Initialize the 'inven' object
    invent iv;  // Assuming 'inven' is a class with the 'inven()' method

    bool running = true;
    SDL_Event event;

    // Main loop
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
            if (event.type == SDL_KEYDOWN) {
                // Check if the 'Q' key is pressed
                if (event.key.keysym.sym == SDLK_q) {
                    // When 'Q' is pressed, call the 'inven' method to run 's1'
                    std::string s1 = iv.inven(renderer);
                    std::cout << s1 << std::endl;  // Print result from s1 (if necessary)
                }
            }
        }

        // Clear the screen
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);  // Set background to black
        SDL_RenderClear(renderer);

        // Add game rendering code here if needed (e.g., draw objects, UI, etc.)

        // Present renderer (update the screen)
        SDL_RenderPresent(renderer);
    }

    // Clean up and quit SDL
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();

    return 0;
}
