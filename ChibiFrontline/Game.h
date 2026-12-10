#pragma once
#include <SDL3/SDL.h>
#include "Unit.h"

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
	SDL_Window* window;
	SDL_Renderer* renderer;
	Unit* mainUnit = nullptr;
	Unit* baseUnit = nullptr;
	Uint64 lastTime = 0;
};

