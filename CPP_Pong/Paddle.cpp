#include "Paddle.h"

#include "Game.h"
#include "utils/math.h"

void Paddle::Move(float dt, float direction)
{
	mRect.y = clamp(mRect.y + speed * direction * dt, 0.0f, (float)Game::sInstance->mHeight - mRect.h);
}
