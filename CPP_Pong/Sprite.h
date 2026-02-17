#pragma once
#include "utils/Rect.h"

class Sprite
{
	SDL_Texture* mTexture = nullptr;

public:
	/// The position and size the sprite should be rendered at.
	///
	/// You may also want to add a float mRotation and change Draw to use SDL_RenderTextureRotated, depending on
	/// your needs.
	Rect mRect{};

	Sprite() = default;

	/// Update the sprite's texture, and optionally sets the size of the sprite to match the texture dimensions.
	void SetTexture(SDL_Texture* texture, bool updateSize = true);

	/// Draw the sprite.
	void Draw(SDL_Renderer* renderer) const;

	/// A virtual destructor since this class will be inherited from, and subclasses may need a destructor.
	virtual ~Sprite() = default;
};
