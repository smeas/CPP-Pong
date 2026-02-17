#pragma once
#include <SDL3/SDL.h>
#include <SDL3/SDL_mixer.h>

#include "Ball.h"
#include "Paddle.h"
#include "utils/Clock.h"
#include "utils/sound.h"
#include "utils/text.h"

#define GAME_WINDOW_TITLE "C++ Pong"

enum Side
{
	SIDE_LEFT = 0,
	SIDE_RIGHT = 1
};

class Game
{
public:
	static constexpr float cFpsCounterUpdateRate = 0.25f; // how often to update the fps counter.

	// Gameplay constants.
	static constexpr float cPaddleSpeed = 240.0f;
	static constexpr float cBallSpeed = 340.0f;
	static constexpr float cSpeedIncreasePerBounce = 8.0f;

	// Singleton pattern.
	static Game* sInstance;

	// Dimensions of the game window.
	int mWidth;
	int mHeight;
	Rect mRect;

	float mLastFpsUpdateTime = 0.0f;

private:
	// A clock to calculate time and delta time. See utils/Clock.h.
	Clock mClock;

	// SDL objects
	SDL_Window* mWindow = nullptr;
	SDL_Renderer* mRenderer = nullptr;
	SDL_Surface* mSurface = nullptr;
	MIX_Mixer* mMixer = nullptr;

	// Game objects
	Paddle mPaddle1;
	Paddle mPaddle2;
	Ball mBall;
	Text mPausedText; // this text never changes, so it is cached in LoadResources.

	// Resources
	SDL_Texture* mPaddleTextures[2] = {};
	SDL_Texture* mBallTexture = nullptr;
	TTF_Font* mBitFont = nullptr;
	SoundClip mSounds[3];

	// Game state
	bool mPaused = false;
	int mScore[2] = {};
	Side mLastScoringSide = SIDE_LEFT;
	Side mLastSpeedupSide = SIDE_LEFT;

public:
	// Setting up some initial state here in the constructor.
	Game(int width, int height)
		: mWidth(width), mHeight(height),
		  mRect(Rect(0, 0, (float)width, (float)height))
	{
		mPaddle1.mRect = Rect(10, 10, 40, 200);
		mPaddle2.mRect = Rect(10, 10, 40, 200);
		mBall.mRect = Rect(400, 300, 40, 40);

		// Singleton pattern.
		sInstance = this;

		mBall.mRect.SetCenter({(float)mWidth / 2, (float)mHeight / 2});
		mPaddle1.mRect.y = ((float)mHeight - mPaddle1.mRect.h) / 2.0f;
		mPaddle2.mRect.y = ((float)mHeight - mPaddle2.mRect.h) / 2.0f;
		mPaddle2.mRect.SetRight((float)mWidth - 10);
		Reset();
	}

	/// This is the main entry point of the game. It will not return until the application is quitting.
	void Run();

private:
	// Initialization and teardown.
	void InitializeSDL();
	void LoadResources();
	void Cleanup();

	// Update loop.
	void EventLoop();
	void HandleKeydown(const SDL_KeyboardEvent& event);
	void Update();
	void Draw();

	// Game logic.
	void Reset();
	void BeginRound();
};
