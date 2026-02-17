#include "Game.h"

#include "utils/image.h"
#include "utils/sound.h"

Game* Game::sInstance;

void Game::Run()
{
	InitializeSDL();
	LoadResources();
	EventLoop();
}

void Game::InitializeSDL()
{
	// Initialize SDL & Co.
	if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO))
	{
		SDL_Log("SDL_Init failed: %s", SDL_GetError());
		std::exit(1);
	}

	if (!TTF_Init())
	{
		SDL_Log("TTF_Init failed: %s", SDL_GetError());
		std::exit(1);
	}

	if (!MIX_Init())
	{
		SDL_Log("MIX_Init failed: %s", SDL_GetError());
		std::exit(1);
	}

	// Create the window.
	mWindow = SDL_CreateWindow(GAME_WINDOW_TITLE, mWidth, mHeight, 0);
	if (mWindow == nullptr)
	{
		SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
		std::exit(1);
	}

	//SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1"); // enable linear filtering

	// Setup a renderer for the window.
	mRenderer = SDL_CreateRenderer(mWindow, nullptr);
	if (mRenderer == nullptr)
	{
		SDL_Log("SDL_GetRenderer failed: %s", SDL_GetError());
		std::exit(1);
	}

	// Enable vsync.
	SDL_SetRenderVSync(mRenderer, 1);

	mSurface = SDL_GetWindowSurface(mWindow);
	if (mSurface == nullptr)
	{
		SDL_Log("SDL_GetWindowSurface failed: %s", SDL_GetError());
		std::exit(1);
	}


	// Setup audio.
	// SDL_AudioSpec spec;
	// spec.format = SDL_AUDIO_S16;
	// spec.channels = 1;
	// spec.freq = 44100;
	mMixer = MIX_CreateMixerDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
	if (mMixer == nullptr)
	{
		SDL_Log("MIX_CreateMixerDevice failed: %s", SDL_GetError());
		std::exit(1);
	}
}

void Game::LoadResources()
{
	mPaddleTextures[0] = LoadTexture(mRenderer, "Resources/paddle1.png");
	mPaddleTextures[1] = LoadTexture(mRenderer, "Resources/paddle2.png");
	mBallTexture = LoadTexture(mRenderer, "Resources/ball.png");
	mBitFont = LoadFont("Resources/bit5x3.ttf", 72);
	mSounds[0].LoadFromFile(mMixer, "Resources/pongblip1.wav");
	mSounds[1].LoadFromFile(mMixer, "Resources/pongblip2.wav");
	mSounds[2].LoadFromFile(mMixer, "Resources/pongblip3.wav");

	if (mPaddleTextures[0] == nullptr
		|| mPaddleTextures[1] == nullptr
		|| mBallTexture == nullptr
		|| mBitFont == nullptr)
	{
		SDL_Log("Failed to load some assets.\n");
		std::exit(1);
	}

	mPaddle1.SetTexture(mPaddleTextures[0]);
	mPaddle2.SetTexture(mPaddleTextures[1]);
	mBall.SetTexture(mBallTexture);

	mPausedText.UpdateText(mRenderer, mBitFont, "Paused");
}

void Game::Cleanup()
{
	SDL_DestroyTexture(mPaddleTextures[0]);
	SDL_DestroyTexture(mPaddleTextures[1]);
	SDL_DestroyTexture(mBallTexture);

	TTF_CloseFont(mBitFont);

	mSounds[0].Destroy();
	mSounds[1].Destroy();
	mSounds[2].Destroy();
	MIX_DestroyMixer(mMixer);

	SDL_DestroyRenderer(mRenderer);
	SDL_DestroyWindow(mWindow);

	MIX_Quit();
	TTF_Quit();
	SDL_Quit();
}

void Game::EventLoop()
{
	bool quit = false;
	SDL_Event event;

	// This loops forever until the application quits.
	while (!quit)
	{
		while (SDL_PollEvent(&event))
		{
			switch (event.type)
			{
			case SDL_EVENT_QUIT:
				quit = true;
				break;

			case SDL_EVENT_KEY_DOWN:
				HandleKeydown(event.key);
				break;

			default: break;
			}
		}

		// Render a frame.
		mClock.Tick(); // This updates the clock that keeps track of delta time.

		if (!mPaused)
		{
			// Skip calling update if the game is paused. This way, the game will not progress.
			Update();
		}

		Draw();
		SDL_RenderPresent(mRenderer);
	}
}

void Game::HandleKeydown(const SDL_KeyboardEvent& event)
{
	if (event.key == SDLK_ESCAPE)
	{
		// Toggle paused with escape.
		mPaused = !mPaused;
	}
}

void Game::Update()
{
	const bool* keyState = SDL_GetKeyboardState(nullptr);

	// Movement
	if (keyState[SDL_SCANCODE_W])
		mPaddle1.Move(mClock.DeltaTime(), -1);
	if (keyState[SDL_SCANCODE_S])
		mPaddle1.Move(mClock.DeltaTime(), 1);

	if (keyState[SDL_SCANCODE_UP])
		mPaddle2.Move(mClock.DeltaTime(), -1);
	if (keyState[SDL_SCANCODE_DOWN])
		mPaddle2.Move(mClock.DeltaTime(), 1);

	mBall.Move(mClock.DeltaTime());


	// Collision
	if (mBall.PaddleCollision(mPaddle1.mRect))
	{
		if (mLastSpeedupSide != SIDE_LEFT)
		{
			mBall.mVelocity.SetMagnitude(mBall.mVelocity.Magnitude() + cSpeedIncreasePerBounce);
			mLastSpeedupSide = SIDE_LEFT;
		}

		mSounds[0].Play();
	}
	else if (mBall.PaddleCollision(mPaddle2.mRect))
	{
		if (mLastSpeedupSide != SIDE_RIGHT)
		{
			mBall.mVelocity.SetMagnitude(mBall.mVelocity.Magnitude() + cSpeedIncreasePerBounce);
			mLastSpeedupSide = SIDE_RIGHT;
		}

		mSounds[1].Play();
	}

	if (mBall.WallCollision((float)mWidth, (float)mHeight))
	{
		mSounds[2].Play();
	}


	// Scoring
	if (mBall.mRect.Left() >= (float)mWidth)
	{
		mScore[SIDE_LEFT] += 1;
		mLastScoringSide = SIDE_LEFT;
		BeginRound();
	}
	else if (mBall.mRect.Right() < 0.0f)
	{
		mScore[SIDE_RIGHT] += 1;
		mLastScoringSide = SIDE_RIGHT;
		BeginRound();
	}
}

void Game::Draw()
{
	// Update the FPS counter in window title at regular intervals.
	if (mClock.Time() - mLastFpsUpdateTime > cFpsCounterUpdateRate)
	{
		// NOTE: This is not the best way to create an FPS display. Due to fluctuations from frame to frame, you really
		// want to smooth the delta time, before calculating an FPS value from it. This could be done by storing the
		// delta time values from the last X frames, and instead using the average of those for display.

		// Simple string formatting procedure, using C's sprintf.
		char titleBuffer[255];
		(void)sprintf_s(titleBuffer, _countof(titleBuffer), "%s - %.2f FPS (%.2f ms)",
			GAME_WINDOW_TITLE,
			1.0f / mClock.DeltaTime(),
			mClock.DeltaTime() * 1000.0f);

		SDL_SetWindowTitle(mWindow, titleBuffer);

		mLastFpsUpdateTime = mClock.Time();
	}

	// Clear the screen.
	SDL_SetRenderDrawColor(mRenderer, 52, 201, 235, 255);
	SDL_RenderClear(mRenderer);

	// Draw mid line.
	SDL_SetRenderDrawColor(mRenderer, 200, 200, 200, 255);
	SDL_RenderLine(mRenderer, (float)mWidth / 2, 0, (float)mWidth / 2, (float)mHeight);

	mPaddle1.Draw(mRenderer);
	mPaddle2.Draw(mRenderer);
	mBall.Draw(mRenderer);

	// Draw score.
	{
		const Vec2 topCenter = Vec2((float)mWidth / 2.0f, 10);
		DrawText(mRenderer, mBitFont, std::to_string(mScore[SIDE_LEFT]), topCenter - Vec2(15, 0), TEXT_ALIGN_RIGHT);
		DrawText(mRenderer, mBitFont, std::to_string(mScore[SIDE_RIGHT]), topCenter + Vec2(25, 0), TEXT_ALIGN_LEFT);
	}

	if (mPaused)
	{
		mPausedText.Draw(Vec2(((float)mWidth - mPausedText.mRect.w) / 2.0f + 5,
		                      ((float)mHeight - mPausedText.mRect.h) / 2.0f));
	}
}

void Game::Reset()
{
	mScore[0] = 0;
	mScore[1] = 0;
	mLastScoringSide = SIDE_LEFT;
	mLastSpeedupSide = SIDE_LEFT;
	BeginRound();
}

void Game::BeginRound()
{
	const float direction = mLastScoringSide == SIDE_LEFT ? -1.0f : 1.0f;

	mBall.mRect.SetCenter(Vec2((float)mWidth / 2, (float)mHeight / 2));
	mBall.mVelocity = Vec2(direction, 0.1f).Normalized() * cBallSpeed;
}
