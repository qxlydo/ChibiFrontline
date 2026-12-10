#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <string>


class Unit
{
public:
	Unit(SDL_Renderer* renderer, const char* path, SDL_FRect dest, SDL_FRect src, int speed, int attackRange);
	~Unit();
	virtual void draw();
	virtual void update(float deltaTime);
	SDL_FRect getDest() const { return dest; }
	void setSpeed(int newSpeed) { speed = newSpeed; }
private:
	SDL_Renderer* renderer = nullptr;
	SDL_FRect src;
	SDL_FRect dest;
	SDL_Texture* texture = nullptr;
	int speed;
	std::string path;
	int attackRange;
};