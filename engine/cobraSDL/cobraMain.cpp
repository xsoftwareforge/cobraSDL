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

#include "cobraglobals.h"
#ifdef COBRA_SDL3
	#include <SDL3/SDL.h>
#else
	#include <SDL2/SDL.h>
#endif

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

#include <assert.h>
#include <vector>
#include <time.h>
#include <algorithm>

#include "cobraMain.h"
#include "cobraMath.h"
#include "errorlog.h"
#include "cobraRender2D.h"

float gFrameTime = 0.f; // we need that Global for timming
float gGameTime  = 0.f;

//--------------------------------------------------------------------------------------
CobraMain::CobraMain() {
	CobraBaseObject();
	mSettings.ScreenWidth  = 1152; //800;
	mSettings.ScreenHeight = 648; //600;
	mSettings.FullScreen   = false;
	mSettings.Vsync		   = true;
	mSettings.Fsaa		   = 0;
	mSettings.minDt		   = 16; // max 32 ?
	mSettings.ScaleScreen  = true;

	mSettings.Caption        = "Cobra";
	mSettings.Version        = "0.251215";
	mSettings.IconFilename   = nullptr;
	mSettings.CursorFilename = nullptr;
	mSettings.cursorHotSpotX = 0;
	mSettings.cursorHotSpotY = 0;

	mScreen = nullptr;
	mEngineQuadtree = nullptr;

}

CobraMain::~CobraMain() {

}

//Singleton Magic:
CobraMain* CobraMain::Instance() {
	static CobraMain instance;
	return & instance;
}

//--------------------------------------------------------------------------------------
bool CobraMain::Initialize()
{
#ifndef __EMSCRIPTEN__
	InitErrorLog("cobraSDL.log",this->mSettings.Caption,this->mSettings.Version);
#endif
#ifdef COBRA_SDL3
	Log("Running on SDL3");
#else
	Log("Running on SDL2");
#endif


	mAppStatus.Visible		 = true;
	mAppStatus.Paused		 = false;
	mAppStatus.MouseFocus	 = true;
	mAppStatus.KeyboardFocus = true;

	mLastTick = SDL_GetPerformanceCounter(); //SDL_GetTicks64();

	//seed random number generator
    srand((unsigned) time(nullptr));

	mScreen = new CobraScreen();
	if(mScreen->getVideoFailed())
	{
		Log("Failed to init  Video / Audio  or Shader");
		return false;
	}
	Log("Setup Screen: Resolution:%d x %d, FullScreen: %d"
		,mSettings.ScreenWidth,mSettings.ScreenHeight, mSettings.FullScreen);


	if (!mScreen->prepareMode(mSettings))
	{
		Log("Failed to prepareMode(%d,%d,%d,%d,%d)",mSettings.ScreenWidth,mSettings.ScreenHeight, mSettings.FullScreen, mSettings.Vsync,mSettings.Fsaa);
		return false;
	}
	if (!mScreen->init())
		return false;


	mScreen->setVSync(mSettings.Vsync);

	mScreen->setScaleScreen(mSettings.ScaleScreen);


	if (mSettings.Caption)
		mScreen->setCaption(mSettings.Caption);

	if (mSettings.IconFilename )
		mScreen->setIcon(mSettings.IconFilename);

	if (mSettings.CursorFilename)
		mScreen->setCursor(mSettings.CursorFilename, mSettings.cursorHotSpotX, mSettings.cursorHotSpotY);


	//some informations
	Log("---------------------------------------");
#ifdef COBRA_SDL3 //port back to SDL2 or not it's
	//experimenting SDL_GetCPUCount
	Log("CPU Cores: %d with %dbytes cache, %dMiB RAM."
	, SDL_GetNumLogicalCPUCores(), SDL_GetCPUCacheLineSize()
	, SDL_GetSystemRAM());

	// display
	SDL_DisplayID lDisplayID = SDL_GetDisplayForWindow(getScreen()->getWindow());
	const SDL_DisplayMode *  lDM = new SDL_DisplayMode();
	lDM = SDL_GetCurrentDisplayMode(lDisplayID);
	if (!lDM) {
		Log("SDL failed to get Displaymode: %s", SDL_GetError());
		lDM = SDL_GetDesktopDisplayMode(lDisplayID);
	}
	if (lDM)
		Log("Display (%d) resolution: %dx%d, refresh rate: %6.2f)", lDisplayID, lDM->w, lDM->h, lDM->refresh_rate);
	else
		Log("SDL failed to get DesktopMode: %s", SDL_GetError());
#endif

	Log( "Renderer  : %s",glGetString(GL_RENDERER));
	Log( "Vendor    : %s",glGetString(GL_VENDOR));
	Log( "GLVersion : %s",glGetString(GL_VERSION));
	Log("---------------------------------------");

	//mEngineQuadtree init
	if (mSettings.useQuadTree) {
		mEngineQuadtree = new CobraQuadtree(mSettings.WorldBounds);
	}


	return true;
}
//--------------------------------------------------------------------------------------
void CobraMain::Deinitialize()
{
	// std::vector<CobraTexture *>::iterator curTex;
	// for (curTex=mTextures.begin(); curTex!=mTextures.end(); ++curTex)
	//  {
	// 	SAFE_DELETE((*curTex));
	//  }
	// mTextures.clear();
 //
 //
	// std::vector<CobraBaseObject *>::iterator i;
	// for (i = mQueueObjects.begin(); i != mQueueObjects.end(); ++i)
	//  {
	// 	SAFE_DELETE((*i));
	//  }
	// mQueueObjects.clear();

	// Cleanup Textures
	for (auto* tex : mTextures) {
		SAFE_DELETE(tex);
	}
	mTextures.clear();

	// Cleanup Game Objects
	for (auto* obj : mQueueObjects) {
		auto* baseObj = static_cast<CobraBaseObject*>(obj); // Explicit cast if needed
		SAFE_DELETE(baseObj);
	}
	mQueueObjects.clear();

	SAFE_DELETE(mScreen);

	if (mEngineQuadtree)
	{
		mEngineQuadtree->clear();
		SAFE_DELETE(mEngineQuadtree);
	}

	CloseErrorLog();
}
//--------------------------------------------------------------------------------------
/*
 * add to queue
 *
 */
void CobraMain::queueObject(CobraBaseObject* lObject)
{
	mQueueObjects.push_back(lObject);
}

/**
 * only unqueue
 */
bool CobraMain::unQueueObject(CobraBaseObject* lObject)
{

	auto it = std::find(mQueueObjects.begin(), mQueueObjects.end(), lObject);
	if (it != mQueueObjects.end()) {
		mQueueObjects.erase(it);
		return true;
	}
	// std::vector<CobraBaseObject *>::iterator i;
	// for (i = mQueueObjects.begin(); i != mQueueObjects.end(); ++i)
	// {
	// 	if (lObject == (*i)) {
	// 		mQueueObjects.erase(i);
	// 		return true;
	// 	}
	// }
	return false;
}
/**
 * unqueue from render Queue and add to mDeletedObjects
 */
bool CobraMain::queueDelete(CobraBaseObject* lObject)
{
	// 1. Find the object in the vector
	auto it = std::find(mQueueObjects.begin(), mQueueObjects.end(), lObject);

	// 2. If found, move to deleted list and erase from active queue
	if (it != mQueueObjects.end())
	{
		mDeletedObjects.push_back(*it);
		mQueueObjects.erase(it);
		return true;
	}

	return false;
}
// bool CobraMain::queueDelete(CobraBaseObject* lObject)
// {
// 	std::vector<CobraBaseObject *>::iterator i;
// 	for (i = mQueueObjects.begin(); i != mQueueObjects.end(); ++i)
// 	{
// 		if (lObject == (*i))
// 		{
// 			mDeletedObjects.push_back((*i));
// 			mQueueObjects.erase(i);
// 			return true;
// 		}
// 	}
// 	return false;
// }
//--------------------------------------------------------------------------------------
CobraTexture* CobraMain::loadTransparentTexture(const char* filename, int cols, int rows)
{
	return loadTexture(filename, cols, rows, true);
}
CobraTexture* CobraMain::loadTexture(const char* filename, int cols, int rows, bool setColorKeyAtZeroPixel)
{
   CobraTexture* result = new CobraTexture();
	if (!result->loadTexture(filename, setColorKeyAtZeroPixel)){
		Log("Cannot load graphic: %s", SDL_GetError() );
		assert (false); //call assert!
		return nullptr;
	}
	result->setParts(cols,rows);
	mTextures.push_back(result);
    return result;
}
//--------------------------------------------------------------------------------------
bool CobraMain::toggleFullScreen()
{
  mAppStatus.Visible = false;
  bool result = mScreen->toggleFullScreen();
  mAppStatus.Visible = true; 
  return result;
}
//--------------------------------------------------------------------------------------
void CobraMain::Update(const double& dt)
{
	for (U32 i = 0; i < mQueueObjects.size(); )
	{
		CobraBaseObject* obj = mQueueObjects[i];
		if (obj)
			obj->Update(dt);


		if (i < mQueueObjects.size() && mQueueObjects[i] == obj)
			++i;
	}
}
//--------------------------------------------------------------------------------------

cobraRenderObject* CobraMain::rayCast( const Point2I& lPos )
{

	//FIXME CobraMain::rayCast / quadtree needs  to be fixed .... quadtree does not work as expected!!!

	RectI clickArea = {lPos.x, lPos.y, 1, 1};

	// Query the quadtree to get a list of nearby candidates
	std::vector<cobraRenderObject*> candidates = mEngineQuadtree->retrieve(clickArea);

	dLog("-----------------------------------");
	dLog("CobraMain::rayCast(%d,%d) candidates count: %d", lPos.x, lPos.y, candidates.size());

	//sort them by layer:
	std::sort(candidates.begin(), candidates.end(),
			  [](const cobraRenderObject* a, const cobraRenderObject* b) {
				  // return a->getLayer() < b->getLayer(); // Sorts ASCENDING (lowest layer first)
					return a->getLayer() > b->getLayer(); // Sorts DESCENDING (highest layer first)
			  }
	);

	for (auto it = candidates.rbegin(); it != candidates.rend(); ++it) {
		cobraRenderObject* hit = *it;
		RectI hitBounds = hit->getRectI();

		dLog("\t compare %d,%d,%d,%d with %d,%d,%d,%d"
			, clickArea.x,clickArea.y,clickArea.w,clickArea.h
			, hitBounds.x,hitBounds.y,hitBounds.w,hitBounds.h
		);

		if (checkAABBIntersection(clickArea, hitBounds)) {
			return hit;
		}
	}
	dLog("-----------------------------------");

	return nullptr;

}
//--------------------------------------------------------------------------------------
void CobraMain::Draw() {
	assert(mScreen);
    /* layers ... init */ 
	glEnable(GL_DEPTH_TEST);   
	glDepthFunc(GL_LEQUAL);

	// Inside your main render loop, before drawing anything:
	glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
	// ADD GL_DEPTH_BUFFER_BIT TO THE CLEAR COMMAND:
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


	//Camera
	Render2D.beginFrame();

	for (auto* obj : mQueueObjects)
	{
		if (obj && obj->getVisible())
		{
			obj->Draw();
		}
	}
	// std::vector<CobraBaseObject *>::iterator curObj;
	// for ( curObj = mQueueObjects.begin(); curObj != mQueueObjects.end(); ++curObj)
	// {
	// 	if ((*curObj) && (*curObj)->getVisible())
	// 		(*curObj)->Draw();
	// }

	onDraw();
	/* layers ... end */ 
    glClear(GL_DEPTH_BUFFER_BIT);
    glDisable(GL_DEPTH_TEST);
}
//--------------------------------------------------------------------------------------
#ifdef __EMSCRIPTEN__
//-------------------------------------------------------------------------------
// Audio webGL :
//-------------------------------------------------------------------------------
void HandleAudioResume() {
	// This JavaScript snippet checks if the context is suspended and resumes it.
	// In SDL, the AudioContext is usually stored on the 'Module' or 'SDL2' object.
	MAIN_THREAD_EM_ASM({
		if (typeof SDL2 !== 'undefined' && SDL2.audioContext && SDL2.audioContext.state === 'suspended') {
			SDL2.audioContext.resume().then(() => {
				console.log('AudioContext resumed successfully!');
			});
		}
		// If using SDL3 or a different wrapper:
		if (window.audioContext && window.audioContext.state === 'suspended') {
			window.audioContext.resume();
		}
	});
}
//-------------------------------------------------------------------------------
// webGL main loop:
//-------------------------------------------------------------------------------
// This wrapper bridges the C-style callback to your C++ class instance
void emscripten_loop_wrapper(void* arg)
{
	// On the first mouse click or key press, try to resume
	static bool audioResumed = false;
	if (!audioResumed) {
		// Check for any SDL input event
		SDL_Event event;
		if (SDL_PeepEvents(&event, 1, SDL_PEEKEVENT, SDL_EVENT_MOUSE_BUTTON_DOWN, SDL_EVENT_KEY_DOWN) > 0) {
			HandleAudioResume();
			audioResumed = true;
		}
	}
	CobraMain* app = static_cast<CobraMain*>(arg);
	app->IterateFrame();
}
#endif
//--------------------------------------------------------------------------------------
void CobraMain::Execute() {
	if (!Initialize()) {
		Log("App init failed: %s", SDL_GetError());
		exit(1);
	}

	mPerformanceFrequency = SDL_GetPerformanceFrequency();
	// INITIALIZE time once here before the loop starts
	mLastTick = SDL_GetPerformanceCounter();
	mRunning = true;

	#ifdef __EMSCRIPTEN__
	// 0 = use requestAnimationFrame, 1 = simulate infinite loop
	emscripten_set_main_loop_arg(emscripten_loop_wrapper, this, 0, 1);
	emscripten_set_main_loop_timing(EM_TIMING_RAF, 1); //force RAF
	#else
	while (mRunning) {
		IterateFrame();
	}
	Deinitialize(); // Cleanup once on Desktop
	#endif
}

//--------------------------------------------------------------------------------------

void CobraMain::IterateFrame() {
	SDL_Event E;

	// 1. Process ALL pending events in a loop to avoid input lag
	while (SDL_PollEvent(&E)) {
		switch (E.type) {
#ifdef COBRA_SDL3
			case SDL_EVENT_QUIT:
				mRunning = false;
				break;
			case SDL_EVENT_WINDOW_SHOWN:
				mAppStatus.Visible = true;
				getScreen()->updateWindowSize(getScreen()->getWidth(), getScreen()->getHeight());
				break;
			case SDL_EVENT_WINDOW_HIDDEN:
				mAppStatus.Visible = false;
				break;
			case SDL_EVENT_WINDOW_FOCUS_GAINED:
				mAppStatus.KeyboardFocus = true;
				break;
			case SDL_EVENT_WINDOW_FOCUS_LOST:
				mAppStatus.KeyboardFocus = false;
				break;
			case SDL_EVENT_WINDOW_RESIZED:
				getScreen()->updateWindowSize((int)E.window.data1, (int)E.window.data2);
				onWindowSizeChanged();
				break;
			case SDL_EVENT_MOUSE_MOTION:
				float lX, lY;
				lX = E.motion.x;
				lY = E.motion.y;
				mAppStatus.RealMousePos = { (int) lX, (int)lY };
				mAppStatus.MouseX = (int)(lX / mScreen->getScaleX());
				mAppStatus.MouseY = (int)(lY / mScreen->getScaleY());
				break;
			case SDL_EVENT_KEY_UP:
			case SDL_EVENT_KEY_DOWN:
				onKeyEvent(E.key);
				break;
			case SDL_EVENT_MOUSE_BUTTON_DOWN:
			case SDL_EVENT_MOUSE_BUTTON_UP:
				onMouseButtonEvent(E.button);
				break;
#else // <<<<<<<<<<< SDL3 ** SDL2 >>>>>>>>>>>>>>>>>>
			case SDL_QUIT:
				mRunning = false;
				break;
			case SDL_WINDOWEVENT:
				if (E.window.event == SDL_WINDOWEVENT_SHOWN) mAppStatus.Visible = true;
				if (E.window.event == SDL_WINDOWEVENT_HIDDEN) mAppStatus.Visible = false;
				if (E.window.event == SDL_WINDOWEVENT_RESIZED) {
					getScreen()->updateWindowSize(E.window.data1, E.window.data2);
					onWindowSizeChanged();
				}
				break;
			case SDL_MOUSEMOTION: {
				int lxi, lyi;
				SDL_GetMouseState(&lxi, &lyi);
				mAppStatus.RealMousePos = {lxi, lyi };
				mAppStatus.MouseX = (int)((float)lxi / mScreen->getScaleX());
				mAppStatus.MouseY = (int)((float)lyi / mScreen->getScaleY());
				break;
			}
			case SDL_KEYUP:
			case SDL_KEYDOWN:
				onKeyEvent(E.key);
				break;
#endif // <<<<<<<<<<< SDL2
		}
		onEvent(E);
	}

	// 2. Quit check for Emscripten
	if (!mRunning) {
		#ifdef __EMSCRIPTEN__
		Deinitialize();
		emscripten_cancel_main_loop();
		#endif
		return;
	}

	// 3. Handle Visibility/Pause
	if (!mAppStatus.Visible || mAppStatus.Paused) {
		#ifndef __EMSCRIPTEN__
		// Only block on native desktop; Web must never block
		SDL_WaitEventTimeout(nullptr, 100);
		#endif
		mLastTick = SDL_GetPerformanceCounter();
		return;
	}

	// 4. Time Calculation
	mTickCount = SDL_GetPerformanceCounter();
	gFrameTime = (double)(mTickCount - mLastTick) / (double)mPerformanceFrequency * 1000.0;

	// 5. Delta Time Cap (Prevent logic jumps if browser tab was suspended)
	if (gFrameTime > 200.0) gFrameTime = 16.66;

	// 6. Frame Limiter (Native only)
	if (mSettings.minDt > 0.f && gFrameTime < mSettings.minDt) {
		#ifndef __EMSCRIPTEN__
		SDL_Delay((Uint32)(mSettings.minDt - gFrameTime));
		#endif
		mTickCount = SDL_GetPerformanceCounter();
		gFrameTime = (double)(mTickCount - mLastTick) / (double)mPerformanceFrequency * 1000.0;
	}

	mFPS = 1000.f / (float)gFrameTime;
	gGameTime += (float)gFrameTime / 1000.f;

	// 7. Update & Render
	Update(gFrameTime);
	Draw();
	SDL_GL_SwapWindow(mScreen->getWindow());

	// 8. Update LastTick AFTER the frame is finished
	mLastTick = mTickCount;

	// 9. Memory Cleanup
	if (!mDeletedObjects.empty()) {
		for (auto* obj : mDeletedObjects) {
			delete obj;
		}
		mDeletedObjects.clear();
	}
}

// // pre emscripten:
// void CobraMain::IterateFrame()
// {
// 	SDL_Event 	E;
// 	// U32 lDt;
//
// 	if(SDL_PollEvent(&E)) {
// 		switch(E.type)	{
// 	#ifdef COBRA_SDL3
// 			case SDL_EVENT_QUIT:
// 					mRunning = false;
// 					break;
// 		case SDL_EVENT_WINDOW_SHOWN:
// 			mAppStatus.Visible = true;
// 			//make sure the size is correct
// 			getScreen()->updateWindowSize(getScreen()->getWidth(), getScreen()->getHeight());
// 			break;
// 			//cant test not called on my windowmanager ?! case SDL_WINDOWEVENT_MINIMIZED:
// 		case SDL_EVENT_WINDOW_HIDDEN:
// 			mAppStatus.Visible = false;
// 			break;
//
// 		case SDL_EVENT_WINDOW_FOCUS_GAINED:
// 			mAppStatus.KeyboardFocus = true;
// 			break;
// 		case SDL_EVENT_WINDOW_FOCUS_LOST:
// 			mAppStatus.KeyboardFocus = false;
// 			break;
//
// 		case SDL_EVENT_WINDOW_MOUSE_ENTER:
// 			mAppStatus.MouseFocus = true;
// 			break;
// 		case SDL_EVENT_WINDOW_MOUSE_LEAVE:
// 			mAppStatus.MouseFocus = false;
// 			break;
// 		case SDL_EVENT_WINDOW_RESIZED:
// 			getScreen()->updateWindowSize(E.window.data1, E.window.data2);
// 			onWindowSizeChanged();
// 			break;
//
// 		case SDL_EVENT_MOUSE_MOTION:
// 			float lX, lY;
// 			SDL_GetMouseState(&lX, &lY);
// 			lX /= mScreen->getScaleX();
// 			lY /= mScreen->getScaleY();
// 			mAppStatus.MouseX = (S32)lX;
// 			mAppStatus.MouseY = (S32)lY;
// 			break;
// 		case SDL_EVENT_KEY_UP:
// 		case SDL_EVENT_KEY_DOWN:
// 			onKeyEvent(E.key);
// 			break;
// 		case SDL_EVENT_MOUSE_BUTTON_DOWN:
// 		case SDL_EVENT_MOUSE_BUTTON_UP:
// 			onMouseButtonEvent(E.button);
// 			break;
// 	#else // SDL2 event constants
// 			case SDL_QUIT:
// 					mRunning = false;
// 					break;
// 			case SDL_WINDOWEVENT:
// 				switch (E.window.event) {
// 					case SDL_WINDOWEVENT_SHOWN:
// 						mAppStatus.Visible = true;
// 						//make sure the size is correct
// 						getScreen()->updateWindowSize(getScreen()->getWidth(), getScreen()->getHeight());
// 						break;
// 					case SDL_WINDOWEVENT_HIDDEN:
// 						mAppStatus.Visible = false;
// 						break;
// 					case SDL_WINDOWEVENT_FOCUS_GAINED:
// 						mAppStatus.KeyboardFocus = true;
// 						break;
// 					case SDL_WINDOWEVENT_FOCUS_LOST:
// 						mAppStatus.KeyboardFocus = false;
// 						break;
// 					case SDL_WINDOWEVENT_ENTER:
// 						mAppStatus.MouseFocus = true;
// 						break;
// 					case SDL_WINDOWEVENT_LEAVE:
// 						mAppStatus.MouseFocus = false;
// 						break;
// 					case SDL_WINDOWEVENT_RESIZED:
// 						getScreen()->updateWindowSize(E.window.data1, E.window.data2);
// 						onWindowSizeChanged();
// 						break;
// 					default: break;
// 				}
// 				break;
// 			case SDL_MOUSEMOTION:
// 			{
// 				int lxi, lyi;
// 				SDL_GetMouseState(&lxi, &lyi);
// 				float lX = (float)lxi / mScreen->getScaleX();
// 				float lY = (float)lyi / mScreen->getScaleY();
// 				mAppStatus.MouseX = (int)lX;
// 				mAppStatus.MouseY = (int)lY;
// 				break;
// 			}
// 			case SDL_KEYUP:
// 			case SDL_KEYDOWN:
// 				onKeyEvent(E.key);
// 				break;
// 			case SDL_MOUSEBUTTONDOWN:
// 			case SDL_MOUSEBUTTONUP:
// 				onMouseButtonEvent(E.button);
// 				break;
// 	#endif
// 		} //switch E.type
// 		onEvent(E);
// 	} else	{ //POLL
//
//
// 		if(!mAppStatus.Visible || mAppStatus.Paused)
// 		{
// 			SDL_WaitEvent(nullptr);
// 			mLastTick = SDL_GetPerformanceCounter(); //SDL_GetTicks64(); //<< set lastTick else we get out of sync!!
// 		}
// 		else
// 		{
// 			mTickCount = SDL_GetPerformanceCounter(); //SDL_GetTicks64();
//
// 			// gFrameTime == lDt!
// 			gFrameTime = (double)( mTickCount-mLastTick) / (double)mPerformanceFrequency * 1000.0;
//
// 			if (mSettings.minDt > 0.f && gFrameTime < mSettings.minDt ) //reduce load
// 			{
// 				SDL_Delay( (Uint32)(mSettings.minDt - gFrameTime) );
// 				mTickCount = SDL_GetPerformanceCounter(); //SDL_GetTicks64();
// 				gFrameTime = (double)( mTickCount-mLastTick) / (double)mPerformanceFrequency * 1000.0;
// 			}
//
// 			mFPS =  1000.f / gFrameTime;
// 			gGameTime += gFrameTime / 1000.f;
//
// 			Update (gFrameTime);
// 			Draw();
// 			SDL_GL_SwapWindow(mScreen->getWindow());
//
// 			mLastTick = mTickCount;
//
// 			//cleanup deleted objects
// 			std::vector<CobraBaseObject *>::iterator i;
// 			for (i = mDeletedObjects.begin(); i != mDeletedObjects.end(); ++i)
// 			{
// 				SAFE_DELETE((*i));
// 			}
// 			mDeletedObjects.clear();
// 		}
// 	}
//
// }
//--------------------------------------------------------------------------------------
void CobraMain::TerminateApplication(void)
{
	static SDL_Event Q;					

	Q.type = SDL_EVENT_QUIT;

	if(!SDL_PushEvent(&Q))
	{
		exit(1);
	}
	return;
}
//--------------------------------------------------------------------------------------
