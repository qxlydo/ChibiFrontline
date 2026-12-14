#include "Animation.h"

Animation::Animation()
{
}

Animation::~Animation()
{
}

void Animation::showAnimation(animationProperties animation, SDL_FRect& src, int sizeSprite)
{
	Uint64 now = SDL_GetTicks();
	Uint64 delay = now - lastUpdate;
	if (delay >= static_cast<Uint64>(animation.animationDelay))
	{
		lastUpdate = now;
		currentIndex = (currentIndex + 1) % animation.frames;
		src.x = static_cast<float>(currentIndex * sizeSprite);
		src.y = static_cast<float>(sizeSprite * animation.y);
	}
}
