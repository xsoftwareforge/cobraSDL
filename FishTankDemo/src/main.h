#ifndef _MAIN_H_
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

