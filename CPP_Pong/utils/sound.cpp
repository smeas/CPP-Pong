#include "sound.h"

void SoundClip::LoadFromFile(MIX_Mixer* mixer, const char* path)
{
	SDL_assert(mixer);
	Destroy();

	mMixer = mixer;
	mData = MIX_LoadAudio(mMixer, path, true);
	if (mData == nullptr)
	{
		SDL_Log("Failed to load audio file: %s\n", path);
		std::exit(1);
	}

	mTrack = MIX_CreateTrack(mixer);
	if (mTrack == nullptr)
	{
		SDL_Log("MIX_CreateTrack failed: %s\n", SDL_GetError());
		std::exit(1);
	}

	MIX_SetTrackAudio(mTrack, mData);
	MIX_SetTrackGain(mTrack, sGlobalVolume); // NOTE: lower the volume globally
}

void SoundClip::Play() const
{
	if (mTrack)
		MIX_PlayTrack(mTrack, 0);
}

void SoundClip::Destroy()
{
	mMixer = nullptr;

	if (mData)
	{
		MIX_DestroyAudio(mData);
		mData = nullptr;
	}

	if (mTrack)
	{
		MIX_DestroyTrack(mTrack);
		mTrack = nullptr;
	}
}
