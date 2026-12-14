#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <string>
#include "Animation.h"
#include "struct.hpp"

class Unit
{
public:
	Unit(SDL_Renderer* renderer, const char* path, SDL_FRect dest, SDL_FRect src, int speed, int attackRange);
	~Unit();
	virtual void draw();
	virtual void update(float deltaTime);
	SDL_FRect getDest() const { return dest; }
	void setSpeed(int newSpeed) { speed = newSpeed; }
	int getAttackRange() const { return attackRange; }
	bool isDead() const;
	int getHP() const;
	void takeDamage(int damage);

private:
	Animation animationHandler;
	void initAnimations();
	SDL_Renderer* renderer = nullptr;
	SDL_FRect src;
	SDL_FRect dest;
	SDL_Texture* texture = nullptr;
	int speed;
	bool isAtack;
	bool isWalk;
	int sizeSprite;
	PlayerAnimationData animations;
	std::string path;
	int attackRange;
	int hp;
	int damage;
};