#pragma once
#include <SDL3/SDL.h>

/// This class is used to calculate the game time and delta time.
///
/// Note that it uses SDL_GetPerformanceCounter for best precision. SDL_GetTicks should *not* be used for this purpose!
class Clock
{
	Uint64 mStartupTime;
	Uint64 mLastTime;
	Uint64 mCurrentTime;
	Uint64 mPerformanceCounterFrequency;

public:
	Clock() : mPerformanceCounterFrequency(SDL_GetPerformanceFrequency())
	{
		mStartupTime = SDL_GetPerformanceCounter();
		mLastTime = mStartupTime;
		mCurrentTime = mStartupTime;
	}

	/// Call this in the beginning of every frame to update the time.
	void Tick()
	{
		mLastTime = mCurrentTime;
		mCurrentTime = SDL_GetPerformanceCounter();
	}

	/// Get the time in seconds since the game started (or more precisely, since the Clock was created).
	float Time() const
	{
		return (float)((double)(mCurrentTime - mStartupTime) / (double)mPerformanceCounterFrequency);
	}

	/// Get the time in seconds since the last frame or Tick().
	float DeltaTime() const
	{
		return (float)((double)(mCurrentTime - mLastTime) / (double)mPerformanceCounterFrequency);
	}
};

