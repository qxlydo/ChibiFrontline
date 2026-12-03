#pragma once
#include <SDL3/SDL.h>

namespace lydo {

    class GameObject {
    public:
        virtual ~GameObject() = default;

        virtual void update(float deltaTime) {}
        virtual void render(SDL_Renderer* renderer) = 0;
    };

}
