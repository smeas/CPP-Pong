#pragma once
#include "Vec2.h"
#include <SDL3/SDL.h>

struct Rect : public SDL_FRect
{
	// float x, y;
	// float width, height;

	Rect() = default;

	Rect(float x, float y, float width, float height)
	{
		this->x = x;
		this->y = y;
		this->w = width;
		this->h = height;
	}

	Rect(const Vec2 &position, const Vec2 &size)
		: Rect(position.x, position.y, size.x, size.y) {}

	// operator SDL_FRect() const
	// {
	// 	return {x, y, width, height};
	// }

	Vec2 GetPosition() const { return {x, y}; }
	Vec2 GetSize() const { return { w, h }; }

	Vec2 Center() const
	{
		return { x + w / 2.0f, y + h / 2.0f };
	}

	float Left() const { return x; }
	float Top() const { return y; }
	float Right() const { return x + w; }
	float Bottom() const { return y + h; }

	void SetPosition(const Vec2 &pos)
	{
		x = pos.x;
		y = pos.y;
	}

	void SetSize(const Vec2 &size)
	{
		w = size.x;
		h = size.y;
	}

	void SetCenter(const Vec2 &pos)
	{
		x = pos.x - w / 2.0f;
		y = pos.y - h / 2.0f;
	}

	void SetLeft(float value) { x = value; }
	void SetTop(float value) { y = value; }
	void SetRight(float value) { x = value - w; }
	void SetBottom(float value) { y = value - h; }

	bool Intersects(const Rect &other) const
	{
		if (Left() >= other.Right() || other.Left() >= Right())
			return false;

		if (Top() >= other.Bottom() || other.Top() >= Bottom())
			return false;

		return true;
	}
};
