#pragma once
#include "utils/Rect.h"
#include "Sprite.h"

class Ball : public Sprite
{
public:
	Vec2 mVelocity;

	void Move(float dt);
	bool WallCollision(float width, float height);
	bool PaddleCollision(const Rect &paddle);
};
