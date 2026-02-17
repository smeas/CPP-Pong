#include "text.h"

void Text::UpdateText(SDL_Renderer* renderer, TTF_Font* font, const std::string& text, const SDL_Color& color)
{
	Destroy();

	mRenderer = renderer;

	// Render the string into a temporary surface (CPU based image).
	SDL_Surface* surface = TTF_RenderText_Blended(font, text.c_str(), text.size(), color);
	if (surface == nullptr)
	{
		SDL_Log("TTF_RenderText_Solid failed: %s", SDL_GetError());
		return;
	}

	// Upload the image to the GPU by creating a texture from it.
	mTexture = SDL_CreateTextureFromSurface(renderer, surface);
	if (mTexture == nullptr)
	{
		SDL_Log("SDL_CreateTextureFromSurface failed: %s", SDL_GetError());
		SDL_DestroySurface(surface);
		return;
	}

	mRect = SDL_FRect{0, 0, (float)surface->w, (float)surface->h};

	// Destroy the temporary CPU copy of the image - we now have it on the GPU where we need it.
	SDL_DestroySurface(surface);
}

void Text::Draw(const Vec2& position, const TextAlign alignment) const
{
	if (!mRenderer || !mTexture)
		return;

	SDL_FRect destRect = {position.x, position.y, (mRect.w), (mRect.h)};

	if (alignment == TEXT_ALIGN_TOP_RIGHT)
	{
		destRect.x -= mRect.w;
	}
	else if (alignment == TEXT_ALIGN_CENTER)
	{
		destRect.x -= mRect.w / 2.0f;
		destRect.y -= mRect.h / 2.0f;
	}

	SDL_RenderTexture(mRenderer, mTexture, &mRect, &destRect);
}

void Text::Destroy()
{
	if (mTexture != nullptr)
	{
		SDL_DestroyTexture(mTexture);
		mTexture = nullptr;
	}
}

TTF_Font* LoadFont(const char* path, int ptSize) {
	TTF_Font* font = TTF_OpenFont(path, (float)ptSize);
	if (font == nullptr)
	{
		SDL_Log("Failed to open font \"%s\": %s", path, SDL_GetError());
	}

	return font;
}

void DrawText(SDL_Renderer* renderer, TTF_Font* font, const std::string& string, const Vec2& position,
	const TextAlign alignment, const SDL_Color& color) {
	Text text;
	text.UpdateText(renderer, font, string, color);
	text.Draw(position, alignment);
}
