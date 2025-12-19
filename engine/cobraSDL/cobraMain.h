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
// Cobra Game Engine
//
// Author: T.Huehn (XXTH)
// Desc  : Main Class handles input and init screen stuff.
//-----------------------------------------------------------------------------
#pragma once
#ifndef _COBRAMAIN_H_
#define _COBRAMAIN_H_
#include "cobraglobals.h"
#ifdef COBRA_SDL3
	#include <SDL3/SDL.h>
#else
	#include <SDL2/SDL.h>
#endif

#include <vector>

#include "cobraBaseObject.h"
#include "cobraTexture.h"
#include "cobraScreen.h"
#include "cobraRenderObject.h"
#include "cobraBitmapFont.h"
#include "cobraAudioStream.h"
#include "cobraQuadtree.h"
#include "cobraCamera.h"





class CobraMain : public CobraBaseObject
{
private:
	CobraScreen* mScreen;
	std::vector<CobraTexture*> mTextures;
	std::vector<CobraBaseObject*> mQueueObjects;
	std::vector<CobraBaseObject*> mDeletedObjects;

	CobraQuadtree* mEngineQuadtree;

	S_AppStatus mAppStatus;

	bool mRunning;

	Uint64 mLastTick;
	Uint64 mTickCount;
	Uint64 mPerformanceFrequency;

	float mFPS = 0.f;
public:
	CobraMain();
	~CobraMain();
	static CobraMain* Instance();

	CobraScreen* getScreen() { return mScreen; }

	CobraTexture* loadTransparentTexture(const char* filename, int cols = 1, int rows = 1);
	CobraTexture* loadTexture(const char* filename, int cols = 1, int rows = 1, bool setColorKeyAtZeroPixel = false);

	bool toggleFullScreen();
	S_Settings mSettings;

	void TerminateApplication();

	S_AppStatus getStatus() { return mAppStatus; }

	// SDL_AudioDeviceID getAudioDevice() { return mAudioDevice; }

	void queueObject(CobraBaseObject* lObject);
	bool unQueueObject(CobraBaseObject* lObject);

	bool queueDelete(CobraBaseObject* lObject); //<< this rock :D

	CobraQuadtree* GetQuadtree() { return mEngineQuadtree; }

	cobraRenderObject* rayCast( const Point2I& lPos );

	void Draw();

	virtual void Execute();
	virtual void IterateFrame();
	virtual bool Initialize();
	virtual void Deinitialize();

	virtual void onEvent(SDL_Event event) {};
	virtual void onKeyEvent(SDL_KeyboardEvent event) {};
	virtual void onMouseButtonEvent(SDL_MouseButtonEvent event) {};
	virtual void onWindowSizeChanged() {};

	virtual void Update(const double& dt);
	virtual void onDraw() {};

	std::vector<CobraBaseObject*> getQueueObjects() { return mQueueObjects; }

	float getFPS() const {return mFPS;}

	void  setPause(bool value) {mAppStatus.Paused=value;}
	bool  togglePause()  { mAppStatus.Paused = !mAppStatus.Paused; return mAppStatus.Paused;}
	bool getPause() const { return mAppStatus.Paused;}
};// class

#endif //#ifndef _COBRAMAIN_H_
