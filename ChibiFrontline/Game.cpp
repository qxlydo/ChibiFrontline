#include "Game.h"


Game::Game() {};
Game::~Game() {};


SDL_AppResult Game::SDL_AppInit() {
	SDL_Init(SDL_INIT_VIDEO);
	SDL_CreateWindowAndRenderer("Сhibi Frontline", 1280, 720, 0, &window, &renderer);
	mainUnit = new Unit(renderer, "assets/units/unit_1.png", {10,550, 32 * 3,54 * 3 }, { 0,0,32,32 }, 80,100);
	baseUnit = new Unit(renderer, "assets/units/enemyBase.png",{1000,500, 54 * 3,72 * 3 }, { 0,0,32,32 }, 0,0);
	lastTime = SDL_GetTicks();
	return SDL_APP_CONTINUE;
}

SDL_AppResult Game::SDL_AppEvent(SDL_Event* event) {

	return SDL_APP_CONTINUE;
}


SDL_AppResult Game::SDL_AppIterate() {
	SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
	SDL_RenderClear(renderer);

	Uint64 currentTime = SDL_GetTicks();

	float deltaTime = (currentTime - lastTime) / 1000.0f;

	lastTime = currentTime;

	if (mainUnit) {
		mainUnit->update(deltaTime);
		mainUnit->draw();
	}

	if (baseUnit) {
		baseUnit->update(deltaTime);
		baseUnit->draw();
	}

	if (mainUnit && baseUnit) {
		float mainRightEdge = mainUnit->getDest().x + mainUnit->getDest().w;
		float baseLeftEdge = baseUnit->getDest().x;
		float distance = baseLeftEdge - mainRightEdge;

		if (distance <= 500.0f) {
			mainUnit->setSpeed(0);
		}
	}

	SDL_RenderPresent(renderer);
	SDL_Delay(16);
	return SDL_APP_CONTINUE;
}

void Game::SDL_AppQuit(SDL_AppResult result)
{
	delete mainUnit;
	mainUnit = nullptr;

	delete baseUnit;
	baseUnit = nullptr;
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
}

	
