#include "image.h"
#include <SDL3/SDL_image.h>

SDL_Texture* LoadTexture(SDL_Renderer* renderer, const char* path)
{
	SDL_Texture* texture = IMG_LoadTexture(renderer, path);
	if (texture == nullptr)
	{
		SDL_Log("Failed to load texture \"%s\": %s", path, SDL_GetError());
	}

	return texture;
}
