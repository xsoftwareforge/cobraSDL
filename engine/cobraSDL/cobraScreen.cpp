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

#include "cobraGL.h"
#include "cobraEmscripten.h"

#ifdef COBRA_SDL3
	#include <SDL3/SDL.h>
#else
	#include <SDL2/SDL.h>
#endif

#include "cobraScreen.h"
#include "errorlog.h"
#include "misc.h"
#include "cobraRender2D.h"


//-------------------------------------------------------------------------------
// Howto:
//  1.) create Object with Videomode, default is OPENGL2D
//  2.) check getVideoFailed(), it true you may terminate the application!
//  3.) call prepare Video to see if the machine can handle your settings
//	4.) call setCaption and optional setIcon
//  5.) call init
//  6.) since Version 0.241126 pseudo FullScreen is used.
//-------------------------------------------------------------------------------
//Con/Destructor
CobraScreen::CobraScreen(VideoMode lVM)
{
	#ifdef COBRA_SDL3
	if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
	#else
	if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0) {
	#endif
		mSDLVideoFailed = true;
		return;
	}
	mSDLVideoFailed = false;
	mWindow		 = nullptr;
	mScreenMode  = lVM;
	setWidth(1152);
	setHeight(648);
	mColor_depth = 32;
	mFullScreen	 = false;
	mVsync		 = true;  // better use minDT!
	mScaleScreen = true; // Scale the screen when resized
	mFsaa		 = 0;    // XXTH not used anymore

	mCaption 	 = "cobraSDL";
	mScaleX 	 = 1.f;
	mScaleY		 = 1.f;
	mMinWindowSize = { 320, 200 };


	mScreenFlags = SDL_WINDOW_OPENGL;
	mScreenFlags |= SDL_WINDOW_RESIZABLE ;



#ifdef __EMSCRIPTEN__
	static int lGL_Context = SDL_GL_CONTEXT_PROFILE_ES;
	static int lGL_MajorVersion = 3;
	static int lGL_MinorVersion = 0;
#else
	static int lGL_Context = SDL_GL_CONTEXT_PROFILE_CORE;
	static int lGL_MajorVersion = 3;
	static int lGL_MinorVersion = 3;
#endif

	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, lGL_MajorVersion);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, lGL_MinorVersion);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,  lGL_Context);
	SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
	SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

}
//-------------------------------------------------------------------------------
CobraScreen::~CobraScreen()
{

	// Shut down your Render2D singleton
	Render2D.shutdown();



	if (mGL_Context) {
		#ifdef COBRA_SDL3
		SDL_GL_DestroyContext(mGL_Context);
		#else
		SDL_GL_DeleteContext(mGL_Context);
		#endif
		mGL_Context = nullptr;
	}


	if (mWindow) {
		SDL_DestroyWindow(mWindow);
		mWindow = nullptr;
	}
}
//-------------------------------------------------------------------------------
//FIXME should be in an extra file ... cleanup...

//-------------------------------------------------------------------------------

bool CobraScreen::toggleFullScreen()
{
	S32 windowFlags = SDL_GetWindowFlags(mWindow);
	bool isFullscreen =
	#ifdef COBRA_SDL3
		(windowFlags & SDL_WINDOW_FULLSCREEN) != 0;
	#else
		(windowFlags & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_FULLSCREEN_DESKTOP)) != 0;
	#endif
	bool targetFullscreen = !isFullscreen;

	#ifdef COBRA_SDL3
	bool lResultBool = SDL_SetWindowFullscreen(mWindow, targetFullscreen);
	#else //SDL2
	S32 mode = targetFullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0;
	bool lResultBool = (SDL_SetWindowFullscreen(mWindow, mode) == 0);
	#endif

	if (!lResultBool)
	{
		Log("Failed to toggle FullScreen !");
		return false;
	}

	mFullScreen = targetFullscreen;


	return true;
}
//-------------------------------------------------------------------------------
void CobraScreen::setVSync(const bool& lEnabled)
{
	mVsync = lEnabled;
	#ifdef __EMSCRIPTEN__
	// On Web, ALWAYS use 1.
	// This uses requestAnimationFrame, matches monitor Hz, and kills the warning.
	SDL_GL_SetSwapInterval(1);
	Log("Emscripten: Forced VSync (requestAnimationFrame) enabled for performance.");

	#else
	// Desktop behavior remains unchanged
	if (!mVsync) {
		SDL_GL_SetSwapInterval(0);
		Log("Vertical sync is disabled.");
	} else {
		SDL_GL_SetSwapInterval(1);
		Log("Vertical sync is enabled.");
	}
	#endif

}
//-------------------------------------------------------------------------------
bool  CobraScreen::prepareMode(const S_Settings& lSettings )
{

	// if(!mScreen->prepareMode(mSettings.ScreenWidth,mSettings.ScreenHeight, mSettings.FullScreen, mSettings.Vsync, mSettings.Fsaa))
	setWidth(lSettings.ScreenWidth);
	setHeight(lSettings.ScreenHeight);
	mColor_depth = 32;
	mFullScreen	 = lSettings.FullScreen;
	mVsync = lSettings.Vsync;
	mFsaa		 = lSettings.Fsaa;
	mMinWindowSize = lSettings.minWindowSize;

	mMaxSprites = lSettings.maxSprites;



	return true;
}
//-------------------------------------------------------------------------------
bool CobraScreen::init()
{
	S32 sdlflags = mScreenFlags;
	if (mFullScreen) {
	#ifdef COBRA_SDL3
		sdlflags |= SDL_WINDOW_FULLSCREEN;
	#else
		sdlflags |= SDL_WINDOW_FULLSCREEN_DESKTOP;
	#endif
	}


	#ifdef COBRA_SDL3
	mWindow = SDL_CreateWindow(mCaption,  getWidth(), getHeight(), sdlflags );
	#else
	mWindow = SDL_CreateWindow(mCaption, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, getWidth(), getHeight(), sdlflags );
	#endif

	if (!mWindow)
	{
		Log("CRITICAL: Failed to create the SDL Window: %s", SDL_GetError());
		return false;
	}

	SDL_SetWindowSize(mWindow,getWidth(),getHeight());
	SDL_SetWindowMinimumSize(mWindow, mMinWindowSize.x, mMinWindowSize.y);


	mGL_Context = SDL_GL_CreateContext(mWindow);

	if (!mGL_Context) {
		Log("CRITICAL:  Failed to create the OpenGL Context: %s", SDL_GetError());
		return false;
	}

	//XXTH_MODERN
#ifndef __EMSCRIPTEN__
	glewExperimental = GL_TRUE;
	glewInit();

	#ifdef COBRA_DEBUG
		// catch OpenGL Errors - Enable it after glewInit()
		#define GL_CHECK_ERROR() checkGLError(__FILE__, __LINE__)
		if (glDebugMessageCallback) {
			glEnable(GL_DEBUG_OUTPUT);
			glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS); // Ensures error is reported exactly when it happens
			glDebugMessageCallback(glDebugOutput, nullptr);
			glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);
			Log("Debug Mode: OpenGL Error Logging Enabled");
		}
	#else
		#define GL_CHECK_ERROR()
		Log("Release Mode: Performance Optimized");
	#endif
#endif //__EMSCRIPTEN__

	//************ DEFAULT VM_OPENGL2D ********
	if (mScreenMode == VM_OPENGL2D) {

		glViewport(0, 0, getWidth(), getHeight());
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		// Smoothing (Optional)
		// glEnable(GL_LINE_SMOOTH);
		// glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);


	} else if (mScreenMode == VM_OPENGL) {

		Log("Error ScreenMode VM_OPENGL (%d) not implemented !", mScreenMode);

	} else {
		Log("Error ScreenMode %d not implemented !", mScreenMode);
	}


	// Set the projection once (or when window resizes)
	// createOrthoMatrix(0.0f, getWidth(), getHeight(), 0.0f, -100.0f, 100.0f, mOrtho);
	Render2D.updateOrto(getWidth(), getHeight());


#ifdef __EMSCRIPTEN__
	initEmScripten(this);
#endif

	if (!Render2D.init(mMaxSprites))
	{
		// Show a message box or log the error
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Renderer Error",
								 "Could not initialize 2D Shader system.", nullptr);
		return false;
	}

	return true;
}
//-------------------------------------------------------------------------------
bool CobraScreen::updateWindowSize(S32 lWidth, S32 lHeight)
{

	mRealScreenSize.x = lWidth;
	mRealScreenSize.y = lHeight;
	//************ DEFAULT VM_OPENGL2D ********
	if (mScreenMode == VM_OPENGL2D) {
		// Set the viewport to top-left corner
		if (mScaleScreen) {
			glViewport(0,0, lWidth, lHeight);
		} else {
			glViewport(0,0, getWidth(), getHeight());
		}

		mScaleX = (float)lWidth / (float)getWidth();
		mScaleY = (float)lHeight / (float)getHeight();

		//update
		// createOrthoMatrix(0.0f, getWidth(), getHeight(), 0.0f, -100.0f, 100.0f, mOrtho);
		Render2D.updateOrto(getWidth(), getHeight());


		// dLog("------------- CobraScreen::updateWindowSize --------------- ");
		// dLog(" New size is %d,%d", lWidth, lHeight);
		// dLog(" ScreenSize  %d,%d", getWidth(), getHeight());
		// dLog(" Mouse scale is  %4.2f,%4.2f", mScaleX, mScaleY);
		// dLog("----------------------------");


	} else /*if (mScreenMode == VM_OPENGL)*/ {
		// not implemented
	}
	return true;

}
//-------------------------------------------------------------------------------
bool CobraScreen::setCaption(const char* lCaption)
{
	if (!mWindow)
		return false;
	mCaption = lCaption;


#ifdef COBRA_SDL3
	if (mWindow && !SDL_SetWindowTitle(mWindow, mCaption)) {
		Log("Failed to set Window Title!!!");
		return false;
	}
#else
	SDL_SetWindowTitle(mWindow, mCaption);
#endif
	return true;
}
//-------------------------------------------------------------------------------
bool CobraScreen::setIcon(const char* lFilename)
{
	if (!mWindow){
		Log("Cant set Icon, init Window first!");
		return false;
	}

	SDL_Surface *Icon;

	if( (Icon = SDL_LoadBMP(lFilename)) == nullptr)
	{
		Log("Unable to load icon: %s", SDL_GetError() );
		return false;
	}

	if( (Icon->w%8) != 0)
	{
		Log("Icon width must be a multiple of 8" );
		#ifdef COBRA_SDL3
		SDL_DestroySurface(Icon);
		#else
		SDL_FreeSurface(Icon);
		#endif

		return false;
	}

	#ifdef COBRA_SDL3
	SDL_SetSurfaceColorKey(Icon, true, *((Uint8 *)Icon->pixels));
	#else
	SDL_SetColorKey(Icon, SDL_TRUE, *((Uint8 *)Icon->pixels));
	#endif

	SDL_SetWindowIcon(mWindow, Icon);

	return true;
}

//-------------------------------------------------------------------------------
bool CobraScreen::setCursor(const char* lFilename,  int hot_x, int hot_y)
{
	if (!mWindow){
		Log("Cant set cursor, init Window first!");
		return false;
	}

	SDL_Surface *myCursor;
	if( (myCursor = SDL_LoadBMP(lFilename)) == nullptr)
	{
		Log("Unable to load cursor: %s", SDL_GetError() );
		return false;
	}

	SDL_Cursor *cursor = SDL_CreateColorCursor(myCursor, hot_x, hot_y);
	if (cursor == nullptr)
	{
		Log("failed to create cursor: %s", SDL_GetError() );
		return false;
	}
	#ifdef COBRA_SDL3
	return SDL_SetCursor(cursor);
	#else
	SDL_SetCursor(cursor);
	return true;
	#endif
}
//-------------------------------------------------------------------------------
