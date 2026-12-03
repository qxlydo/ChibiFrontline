#pragma once


#include "GameObject.hpp"

namespace lydo {

    class Player : public GameObject {
    private:
        SDL_FRect rectangle{
            100.0f,
            100.0f,
            64.0f,
            64.0f
        };

        float speed = 250.0f;

    public:
        void update(float deltaTime) override {
            const bool* keyboard = SDL_GetKeyboardState(nullptr);

            if (keyboard[SDL_SCANCODE_W]) {
                rectangle.y -= speed * deltaTime;
            }

            if (keyboard[SDL_SCANCODE_S]) {
                rectangle.y += speed * deltaTime;
            }

            if (keyboard[SDL_SCANCODE_A]) {
                rectangle.x -= speed * deltaTime;
            }

            if (keyboard[SDL_SCANCODE_D]) {
                rectangle.x += speed * deltaTime;
            }
        }

        void render(SDL_Renderer* renderer) override {
            SDL_SetRenderDrawColor(
                renderer,
                50, 150, 255, 255
            );

            SDL_RenderFillRect(renderer, &rectangle);
        }
    };

}
