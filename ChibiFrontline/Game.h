#pragma once
#include <SDL3/SDL.h>
#include "Unit.h"
#include "Army.h"
#include <SDL3_image/SDL_image.h>
#include <memory>
class Game
{
public:
	Game();
	~Game();
	SDL_AppResult SDL_AppInit();
	SDL_AppResult SDL_AppEvent(SDL_Event* event);
	SDL_AppResult SDL_AppIterate();
	void SDL_AppQuit(SDL_AppResult result);
	

private:
	SDL_Window* window = nullptr;
	SDL_Renderer* renderer = nullptr;;
	SDL_Texture* textureBg = nullptr;
	Unit* mainUnit = nullptr;
	Unit* baseUnit = nullptr;
	Army playerArmy;
	Uint64 lastTime = 0;
	float deltaTime;
};

