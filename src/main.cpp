#include <SDL.h>
#include <SDL_ttf.h>

#include "EffectPanel.hpp"

#include <iostream>
#include <string>

constexpr int WINDOW_WIDTH = 1280;
constexpr int WINDOW_HEIGHT = 720;

int main(int argc, char* argv[]) {
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0) {
        std::cerr << "SDL initialization failed: "
                  << SDL_GetError() << '\n';
        return 1;
    }

    // Initialize fonts
    if (TTF_Init() != 0) {
        std::cerr << "SDL_ttf initialization failed: "
                  << TTF_GetError() << '\n';

        SDL_Quit();
        return 1;
    }

    // Create editor window
    SDL_Window* window = SDL_CreateWindow(
        "Video Editor",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE
    );

    if (!window) {
        std::cerr << "Window creation failed: "
                  << SDL_GetError() << '\n';

        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    // Create renderer
    SDL_Renderer* renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED |
        SDL_RENDERER_PRESENTVSYNC
    );

    if (!renderer) {
        renderer = SDL_CreateRenderer(
            window,
            -1,
            SDL_RENDERER_SOFTWARE
        );
    }

    if (!renderer) {
        std::cerr << "Renderer creation failed: "
                  << SDL_GetError() << '\n';

        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
        return 1;
    }

    // Load Archivo Black
    TTF_Font* font = TTF_OpenFont(
        "fonts/archivo-black.ttf",
        32
    );

    if (!font) {
        std::cerr << "Archivo Black could not be loaded: "
                  << TTF_GetError() << '\n';
    }

    // Initialize effect panel
    EffectPanel effectPanel;

    std::cout << "Video Editor initialized.\n";
    std::cout << "Loaded effects: "
              << effectPanel.getEffects().size()
              << '\n';

    // Main application loop
    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }

            if (event.type == SDL_KEYDOWN &&
                event.key.keysym.sym == SDLK_ESCAPE) {
                running = false;
            }
        }

        // Draw background
        SDL_SetRenderDrawColor(
            renderer,
            24, 24, 30, 255
        );

        SDL_RenderClear(renderer);

        // Draw editor title
        if (font) {
            SDL_Color white = {255, 255, 255, 255};

            SDL_Surface* surface = TTF_RenderUTF8_Blended(
                font,
                "VIDEO EDITOR",
                white
            );

            if (surface) {
                SDL_Texture* texture =
                    SDL_CreateTextureFromSurface(
                        renderer,
                        surface
                    );

                if (texture) {
                    SDL_Rect destination = {
                        30, 25,
                        surface->w,
                        surface->h
                    };

                    SDL_RenderCopy(
                        renderer,
                        texture,
                        nullptr,
                        &destination
                    );

                    SDL_DestroyTexture(texture);
                }

                SDL_FreeSurface(surface);
            }
        }

        SDL_RenderPresent(renderer);
    }

    // Cleanup
    if (font)
        TTF_CloseFont(font);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);

    TTF_Quit();
    SDL_Quit();

    return 0;
}
