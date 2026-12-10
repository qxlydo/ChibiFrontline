#include "Unit.h"

Unit::Unit(SDL_Renderer* renderer, const char* path, SDL_FRect dest, SDL_FRect src, int speed, int attackRange) :
	renderer(renderer), path(path), dest(dest), src(src), speed(speed), attackRange(attackRange)
{
	texture = IMG_LoadTexture(renderer, path);
	if (!texture) {
		SDL_Log("Ошибка загрузки текстуры: %s", SDL_GetError());
	}
	SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);
}


Unit::~Unit()
{
	if (texture) {
		SDL_DestroyTexture(texture);
	}
}

void Unit::draw()
{
	if (texture) {
		SDL_RenderTexture(renderer, texture, nullptr, &dest);
	}
}

void Unit::update(float deltaTime)
{
	dest.x += speed * deltaTime;
}
