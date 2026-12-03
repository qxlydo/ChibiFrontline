
#pragma once

#include <SDL3/SDL.h>

#include <memory>
#include <vector>
#include <utility>

#include "GameObject.hpp"

namespace lydo {

    class Application {
    private:
        SDL_Window* window = nullptr;
        SDL_Renderer* renderer = nullptr;

        bool running = false;

        std::vector<std::unique_ptr<GameObject>> objects;

    public:
        Application();
        ~Application();

        Application(const Application&) = delete;
        Application& operator=(const Application&) = delete;

        void run();

        void update(float deltaTime);
        void render();

        template<typename T, typename... Args>
        T& addObject(Args&&... args) {
            auto object = std::make_unique<T>(
                std::forward<Args>(args)...
            );

            T& reference = *object;

            objects.push_back(std::move(object));

            return reference;
        }
    };

}
