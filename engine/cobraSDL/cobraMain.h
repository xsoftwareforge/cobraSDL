//-----------------------------------------------------------------------------
// Copyright (c) 2012 Ohmtal Game Studio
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
// Cobra Game Game Engine
//
// Author: T.Huehn (XXTH)
// Desc  : Main Class handles input and init screen stuff.
//-----------------------------------------------------------------------------
#ifndef _COBRAMAIN_H_
#define _COBRAMAIN_H_
#include "cobraglobals.h"
#ifdef COBRA_SDL3
	#include <SDL3/SDL.h>
	#include <SDL3/SDL_opengles2.h>
#else
	#include <SDL2/SDL.h>
	#include <SDL2/SDL_opengl.h>
#endif

#include <vector>

#include "cobraBaseObject.h"
#include "cobraTexture.h"
#include "cobraScreen.h"
#include "cobraRenderObject.h"
#include "cobraBitmapFont.h"
#include "cobraAudioStream.h"



// Data Types
typedef struct
{
	bool Visible;
	bool Paused;
	bool MouseFocus;
	bool KeyboardFocus;
	int  MouseX;
	int  MouseY;
}
	S_AppStatus;

struct S_Settings
{
	U32 ScreenWidth;
	U32	ScreenHeight;
	bool FullScreen;
	bool Vsync;
	bool ScaleScreen;
	U32 Fsaa;

	U32 minDt;

	const char* Caption;
	const char* Version;
	const char* IconFilename;
	const char* CursorFilename;
	int cursorHotSpotX, cursorHotSpotY;
	
};


class CobraMain : public CobraBaseObject
{
private:
	CobraScreen* mScreen;
	std::vector<CobraTexture*> mTextures;
	std::vector<CobraBaseObject*> mQueueObjects;
	std::vector<CobraBaseObject*> mDeletedObjects;

	S_AppStatus mAppStatus;

	bool mRunning;

	Uint64 mLastTick;
	Uint64 mTickCount;

	float mFPS;
public:
	CobraMain();
	~CobraMain();
	static CobraMain* Instance();

	CobraScreen* getScreen() { return mScreen; }
	CobraTexture* loadTexture(const char* filename, int cols = 1, int rows = 1, bool setColorKeyAtZeroPixel = false);
	bool toggleFullScreen();
	S_Settings mSettings;

	void TerminateApplication();

	S_AppStatus getStatus() { return mAppStatus; }

	// SDL_AudioDeviceID getAudioDevice() { return mAudioDevice; }

	void queueObject(CobraBaseObject* lObject);
	bool unQueueObject(CobraBaseObject* lObject);

	bool queueDelete(CobraBaseObject* lObject); //<< this rock :D


	void Draw();

	virtual void Execute();
	virtual bool Initialize();
	virtual void Deinitialize();

	virtual void onEvent(SDL_Event) {};
	virtual void onKeyEvent(SDL_KeyboardEvent event) {};
	virtual void onMouseButtonEvent(SDL_MouseButtonEvent event) {};
	virtual void onWindowSizeChanged() {};

	void Update(Uint32 dt);
	virtual void onDraw() {};

	std::vector<CobraBaseObject*> getQueueObjects() { return mQueueObjects; }

	float getFPS() {return mFPS;}

	void  setPause(bool value) {mAppStatus.Paused=value;}
	bool  togglePause() { mAppStatus.Paused = !mAppStatus.Paused; return mAppStatus.Paused;}
	bool  getPause(){ return mAppStatus.Paused;}
};// class

#endif //#ifndef _COBRAMAIN_H_
