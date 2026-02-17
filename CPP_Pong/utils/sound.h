#pragma once

#include <cstdlib>
#include <SDL3/SDL.h>
#include <SDL3/SDL_mixer.h>
#include <utility>

struct SoundClip
{
	static constexpr float sGlobalVolume = 0.25f;

	MIX_Mixer* mMixer = nullptr;
	MIX_Audio* mData = nullptr;
	MIX_Track* mTrack = nullptr;

	SoundClip() = default;
	~SoundClip() { Destroy(); }


	/// Load a sound clip from an audio file.
	void LoadFromFile(MIX_Mixer* mixer, const char* path);

	/// NOTE: If your audio is looping, and you can't understand why, it may be that your audio file contains embedded
	/// metadata that causes SDL3_mixer to loop automatically. If this is the case, you can try a different audio file.
	/// I could not figure out a way to tell SDL3_mixer to ignore this.
	///
	/// To strip this metadata from an audio file, you can use this ffmpeg command:
	/// ffmpeg -i your_sfx.wav -map_metadata -1 output_sfx.wav
	void Play() const;

	void Destroy();


	// This type can not be copied.
	SoundClip(const SoundClip&) = delete;
	SoundClip& operator=(const SoundClip&) = delete;

	// But it can be moved. Use std::move if you need to move it.
	SoundClip(SoundClip&& other) noexcept
	{
		std::swap(mMixer, other.mMixer);
		std::swap(mData, other.mData);
		std::swap(mTrack, other.mTrack);
	}

	SoundClip& operator=(SoundClip&& other) noexcept
	{
		if (this == &other)
			return *this;

		// Swap move pattern. Old data is swapped into the temporary object 'other', which is later destroyed.
		std::swap(mMixer, other.mMixer);
		std::swap(mData, other.mData);
		std::swap(mTrack, other.mTrack);
		return *this;
	}
};
