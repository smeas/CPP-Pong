#pragma once
#include <string>
#include <SDL3/SDL.h>
#include <SDL3/SDL_ttf.h>

#include "Vec2.h"

/// Constants for use with the Text object or DrawText function.
enum TextAlign
{
	TEXT_ALIGN_TOP_LEFT,
	TEXT_ALIGN_TOP_RIGHT,
	TEXT_ALIGN_CENTER,
};

/// This class manages and rasterizes a text object. Great if you have text that does not change every frame, since it
/// can be re-used.
///
/// If you want a quicker way of drawing text, look at the DrawText function further down in this file.
class Text
{
	SDL_Renderer* mRenderer = nullptr;
	SDL_Texture* mTexture = nullptr;

public:
	SDL_FRect mRect{};

	Text() = default;
	~Text() { Destroy(); }


	/// This rasterizes a string into the text object. This must be called before Draw.
	///
	/// This function can be rather expensive, so try not to call it more often than you need.
	void UpdateText(SDL_Renderer* renderer,
					TTF_Font* font,
					const std::string& text,
					const SDL_Color& color = {255, 255, 255, 255});

	/// Draw the text object.
	void Draw(const Vec2& position, const TextAlign alignment = TEXT_ALIGN_TOP_LEFT) const;

	void Destroy();


	// Copying this type is not supported.
	Text(const Text& other) = delete;
	Text& operator=(const Text& other) = delete;

	// But moving is OK. Use std::move() if you need to move it.
	Text(Text&& other) noexcept
		: mTexture(other.mTexture),
		  mRect(other.mRect)
	{
		other.mTexture = nullptr;
	}

	Text& operator=(Text&& other) noexcept
	{
		if (this == &other)
			return *this;

		// Swap move pattern. Old data is swapped into the temporary object 'other', which is later destroyed.
		std::swap(mTexture, other.mTexture);
		mRect = other.mRect;
		return *this;
	}
};

/// Load a font at a specified font size.
TTF_Font* LoadFont(const char* path, int ptSize);

/// Utility function that creates a temporary text object and immediately draws it. This is useful if your text changes every frame.
///
/// If your text does not change every frame, it is more efficient to create and re-use your own Text object, since
/// calling Text::UpdateText is rather expensive.
void DrawText(
	SDL_Renderer* renderer,
	TTF_Font* font,
	const std::string& string,
	const Vec2& position,
	const TextAlign alignment = TEXT_ALIGN_TOP_LEFT,
	const SDL_Color& color = {255, 255, 255, 255});
