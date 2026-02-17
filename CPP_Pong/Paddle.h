#pragma once
#include <SDL3/SDL.h>

#include "Sprite.h"

class Paddle : public Sprite
{
	static constexpr float speed = 256.0f;

public:
	void Move(float dt, float direction);
};
