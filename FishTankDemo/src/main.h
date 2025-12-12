#ifndef _MAIN_H_
//-----------------------------------------------------------------------------
// Copyright (c) 2009..2024 Ohmtal Game Studio
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to
// deal in the Software without restriction, including without limitation the
// rights to use, copy, modify, merge, publish, distribute, sublicense, and/or
// sell copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
// FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS
// IN THE SOFTWARE.
//-----------------------------------------------------------------------------
#define _MAIN_H_

#include "cobraSDL/cobraMain.h"
#include "cobraSDL/misc.h"
#include "cobraSDL/errorlog.h"
#include "globals.h"
#include "myFish.h"
#include "GuiFishLabel.h"

class DemoGame : public CobraMain
{
	typedef CobraMain Parent;
private:
	
	CobraTexture* mFishTextures[FishTypeCount];

    CobraTexture* mBackTex;
    CobraTexture* mRockFarTex;
    CobraTexture* mRockNearTex;

	CobraTexture* mHackNerdTex;
	CobraTexture* mMono16Tex;


	std::vector<myFish*> mFishes;

	Uint32 mFishCount;
	int mFishCounter[FishTypeCount];


	int  mScore;
	int  mScoreInc;
	int  mChallengeTime;
	bool mChallengeRunning;
	bool mFishGoalReached;
	int mFishGoals[FishTypeCount];
	cobraBitmapFont* mScoreLabel;
	cobraBitmapFont* mChallengeTimeLabel;
	cobraBitmapFont* mFishGoalDisplay[FishTypeCount];
	void onChallengeKey();


	cobraBitmapFont* mLabel1;
	cobraBitmapFont* mLabel2;


	GuiFishLabel* mFishLabel[FishTypeCount];


	// FIXME MUSIC cobraAudioStream* mShortSample;
	cobraAudioStream* mPling;
	cobraAudioStream* mPlingeling;
	cobraAudioStream* mBrrooii;
	cobraAudioStream* mFailSound;

	void sortFishes();
public:
	virtual bool Initialize();
	virtual void Deinitialize();
	virtual void Update(Uint32 dt);
	virtual void onDraw();
	virtual void onKeyEvent(SDL_KeyboardEvent event);
	virtual void onMouseButtonEvent(SDL_MouseButtonEvent event);
	DemoGame();
	virtual ~DemoGame() { };

	void spawnFish();
	void respawnFishes(int setNewCount = 0);
	void updateFishCounter();

	void listFishes(); //<<debug stuff


};



#endif

