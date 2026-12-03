
#include "Application.h"

#include <iostream>
#include <stdexcept>

namespace lydo {

    Application::Application() {
        if (!SDL_Init(SDL_INIT_VIDEO)) {
            throw std::runtime_error(SDL_GetError());
        }

        window = SDL_CreateWindow(
            "Chibi Frontline",
            1280,
            720,
            SDL_WINDOW_RESIZABLE
        );

        if (!window) {
            SDL_Quit();
            throw std::runtime_error(SDL_GetError());
        }

        renderer = SDL_CreateRenderer(window, nullptr);

        if (!renderer) {
            SDL_DestroyWindow(window);
            window = nullptr;

            SDL_Quit();

            throw std::runtime_error(SDL_GetError());
        }
    }

    Application::~Application() {
        // Сначала уничтожаем рендерер
        if (renderer) {
            SDL_DestroyRenderer(renderer);
        }

        // Затем окно
        if (window) {
            SDL_DestroyWindow(window);
        }

        SDL_Quit();
    }

    void Application::run() {
        running = true;

        Uint64 lastTime = SDL_GetTicks();

        while (running) {
            Uint64 currentTime = SDL_GetTicks();

            float deltaTime =
                static_cast<float>(currentTime - lastTime) / 1000.0f;

            lastTime = currentTime;

            SDL_Event event;

            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_EVENT_QUIT) {
                    running = false;
                }
            }

            update(deltaTime);
            render();
        }
    }

    void Application::update(float deltaTime) {
        for (auto& object : objects) {
            object->update(deltaTime);
        }
    }

    void Application::render() {
        SDL_SetRenderDrawColor(
            renderer,
            25, 25, 30, 255
        );

        SDL_RenderClear(renderer);

        for (auto& object : objects) {
            object->render(renderer);
        }

        SDL_RenderPresent(renderer);
    }

}
