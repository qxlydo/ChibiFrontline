#include "Game.h"


Game::Game() {};
Game::~Game() {};


SDL_AppResult Game::SDL_AppInit() {
	SDL_Init(SDL_INIT_VIDEO);
	SDL_CreateWindowAndRenderer("Сhibi Frontline", 1200, 670, 0, &window, &renderer);
	textureBg = IMG_LoadTexture(renderer, "assets/bg.png");
	if (!textureBg) {
		SDL_Log("Ошибка загрузки текстуры: %s", SDL_GetError());
	}
	
	baseUnit = new Unit(renderer, "assets/units/enemyBase.png", { 1000.0f, 300.0f, 255.0f * 0.5f, 588.0f * 0.5f }, { 0.0f, 0.0f, 255.0f, 588.0f }, 0, 0);
	return SDL_APP_CONTINUE;
}

SDL_AppResult Game::SDL_AppEvent(SDL_Event* event) {
	if (event->type == SDL_EVENT_KEY_DOWN && !event->key.repeat) {
		if (event->key.scancode == SDL_SCANCODE_E) {
			float randomY = 300.0f + static_cast<float>(SDL_rand(50));
			auto newUnit = std::make_unique<Unit>(renderer, "assets/units/Girl_2/Walk.png", SDL_FRect{ 10, randomY, 128 * 1.5f, 128 * 1.5f }, SDL_FRect{ 0, 0, 128, 128 }, 80, 100);
			playerArmy.addToReserve(std::move(newUnit));

		}
		else if (event->key.scancode == SDL_SCANCODE_SPACE) {
			playerArmy.deployFromReserve();
		}
	}
	return SDL_APP_CONTINUE;
}


SDL_AppResult Game::SDL_AppIterate() {
	SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
	SDL_RenderClear(renderer);

	Uint64 currentTime = SDL_GetTicks();

	float deltaTime = (currentTime - lastTime) / 1000.0f;

	lastTime = currentTime;
	if (textureBg) {
		SDL_RenderTexture(renderer, textureBg, nullptr, NULL);
	}
	// дистанция
	float randomdistance = 200.0f + static_cast<float>(SDL_rand(300));

	playerArmy.update(deltaTime);
	playerArmy.checkStopDistance(baseUnit, randomdistance);
	playerArmy.draw();

	if (baseUnit) {
		baseUnit->update(deltaTime);
		baseUnit->draw();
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
	if (textureBg) {
		SDL_DestroyTexture(textureBg);
	}
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
}

	
