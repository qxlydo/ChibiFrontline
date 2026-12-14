#include "Unit.h"

Unit::Unit(SDL_Renderer* renderer, const char* path, SDL_FRect dest, SDL_FRect src, int speed, int attackRange) :
	renderer(renderer), path(path), dest(dest), src(src), speed(speed), attackRange(attackRange)
{
	texture = IMG_LoadTexture(renderer, path);
	sizeSprite = static_cast<int>(src.w);

	initAnimations();

	if (!texture) {
		SDL_Log("Ошибка загрузки текстуры (%s): %s", path, SDL_GetError());
	}
	SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);
}


Unit::~Unit()
{
	if (texture) {
		SDL_DestroyTexture(texture);
	}
}

void Unit::initAnimations()
{
	animations.walk = { 12, 100, 0 };
}

void Unit::draw()
{
	if (texture) {
		SDL_RenderTexture(renderer, texture, &src, &dest); // Передаем &src вместо nullptr
	}
}

void Unit::update(float deltaTime)
{
	if (speed != 0) {
		dest.x += speed * deltaTime;
		animationHandler.showAnimation(animations.walk, src, sizeSprite);
	}
}

bool Unit::isDead() const
{
	return hp <= 0;
}

int Unit::getHP() const
{
	return hp;
}

void Unit::takeDamage(int damage)
{
	if (isDead())
		return;

	hp -= damage;

	if (hp < 0)
		hp = 0;
	if (isDead()) {
		SDL_Log("Юнит погиб");
	}
}
