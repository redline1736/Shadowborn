#include <SDL2/SDL.h>
#include <iostream>
#include <vector>

struct Platform {
    SDL_Rect rect;
};

bool AABB(const SDL_Rect& a, const SDL_Rect& b) {
    return !(a.x + a.w <= b.x ||
             a.x >= b.x + b.w ||
             a.y + a.h <= b.y ||
             a.y >= b.y + b.h);
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window* window = SDL_CreateWindow(
        "Simple 2D Platformer",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        800, 600,
        0
    );

    SDL_Renderer* renderer = SDL_CreateRenderer(
        window, -1, SDL_RENDERER_ACCELERATED
    );

    // ---------------------------
    // PLAYER SETTINGS
    // ---------------------------
    SDL_Rect player = {100, 100, 40, 40};
    float velX = 0;
    float velY = 0;

    const float speed = 200.0f;
    const float gravity = 800.0f;
    const float jumpForce = -400.0f;

    bool onGround = false;

    // ---------------------------
    // PLATFORMS
    // ---------------------------
    std::vector<Platform> platforms = {
        {{0,   550, 800, 50}},   // ground
        {{200, 450, 200, 30}},   // mid platform
        {{500, 350, 150, 30}},   // small platform
        {{100, 250, 150, 30}}
    };

    bool running = true;
    SDL_Event event;
    Uint32 lastTime = SDL_GetTicks();

    while (running) {
        Uint32 current = SDL_GetTicks();
        float dt = (current - lastTime) / 1000.0f;
        lastTime = current;

        // -------- INPUT --------
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT)
                running = false;
        }

        const Uint8* keys = SDL_GetKeyboardState(NULL);

        velX = 0;
        if (keys[SDL_SCANCODE_LEFT])  velX = -speed;
        if (keys[SDL_SCANCODE_RIGHT]) velX =  speed;

        // Jump
        if (keys[SDL_SCANCODE_SPACE] && onGround) {
            velY = jumpForce;
            onGround = false;
        }

        // -------- PHYSICS --------
        velY += gravity * dt;

        player.x += velX * dt;
        player.y += velY * dt;

        // -------- COLLISION --------
        onGround = false;

        for (auto& p : platforms) {
            if (AABB(player, p.rect)) {
                // Player falling onto platform
                if (velY > 0 && player.y + player.h <= p.rect.y + 20) {
                    player.y = p.rect.y - player.h;
                    velY = 0;
                    onGround = true;
                }else{
			velX = 0;
			velY = 0;
		}
            }
        }

        // -------- DRAW --------
        SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255); // BLUE background
        SDL_RenderClear(renderer);

        // draw platforms (green)
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        for (auto& p : platforms)
            SDL_RenderFillRect(renderer, &p.rect);

        // draw player (red)
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        SDL_RenderFillRect(renderer, &player);

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
