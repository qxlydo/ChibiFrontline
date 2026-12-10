#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "Game.h"
#include "Unit.h"
#include <memory>

Game game;

SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[]) {
	return game.SDL_AppInit();
}

SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event) {
	if (event->type == SDL_EVENT_QUIT){
		return SDL_APP_SUCCESS;
	}
	return game.SDL_AppEvent(event);
}

SDL_AppResult SDL_AppIterate(void* appstate) {
	return game.SDL_AppIterate();
}

void SDL_AppQuit(void* appstate, SDL_AppResult result) {
	game.SDL_AppQuit(result);
}