#include "Sprite.h"

void Sprite::SetTexture(SDL_Texture* texture, bool updateSize)
{
	mTexture = texture;
	Vec2 textureSize = Vec2();
	if (mTexture)
	{
		SDL_GetTextureSize(mTexture, &textureSize.x, &textureSize.y);
	}

	if (updateSize)
	{
		mRect.SetSize(textureSize);
	}
}

void Sprite::Draw(SDL_Renderer* renderer) const
{
	if (!mTexture)
		return;

	SDL_RenderTexture(renderer, mTexture, nullptr, &mRect);
}
