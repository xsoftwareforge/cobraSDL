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
// Desc  : Screen class handles SDL surface
//-----------------------------------------------------------------------------
#pragma once
#ifndef _COBRASCREEN_H_
#define _COBRASCREEN_H_

#include "cobraglobals.h"
#include "cobraTexture.h"



class CobraScreen
{
public:
	enum VideoMode {
		VM_SDL,
		VM_OPENGL,
		VM_OPENGL2D
	};


private:
	SDL_Window* mWindow;
	SDL_GLContext mGL_Context;
	VideoMode mScreenMode;
	S32  _mWidth;
	S32  _mHeight;
	S32  _mCenterX;
	S32  _mCenterY;
	S32  mColor_depth;
	bool mFullScreen;
	bool mVsync;
	bool mScaleScreen;
	float mScaleX, mScaleY;

	const char* mCaption;
	S32  mFsaa;
	Point2I mMinWindowSize;

	U32 mMaxSprites = DEFAULT_MAX_SPRITES;


	bool mSDLVideoFailed;
	S32 mScreenFlags;


	Point2I mRealScreenSize = { 1152, 648 };
	// Point2I mRealMousePos = { 0, 0 };




public:
	CobraScreen(VideoMode lVM = VM_OPENGL2D);
	~CobraScreen();

	SDL_Window * getWindow() { return mWindow; }

	bool getVideoFailed() { return mSDLVideoFailed; }
	bool prepareMode(const S_Settings& lSettings );
	bool init();
	bool updateWindowSize(S32 lWidth, S32 lHeight);
	bool setCaption(const char* lCaption);
	bool setIcon(const char* lFilename);
	bool setCursor(const char* lFilename,  int hot_x = 0, int hot_y = 0);

	void setWidth(S32 value)  { _mWidth =  value; _mCenterX = (S32)(_mWidth/2.f); }
	void setHeight(S32 value) { _mHeight = value; _mCenterY = (S32)(_mHeight/2.f);}
	S32  getWidth()		 const { return _mWidth; }
	S32  getHeight()	 const { return _mHeight; }
	S32  getCenterX()	 const { return _mCenterX; }
	S32  getCenterY()	 const { return _mCenterY; }
	Point2I getRealScreenSize() const { return mRealScreenSize; }

	float getScaleX() const {return mScaleX;}
	float getScaleY() const {return mScaleY;}
	void  setScaleX(const float& value ) {mScaleX = value;}
	void  setScaleY(const float& value ) {mScaleY = value;}


	bool getFullScreen() const { return mFullScreen; }
	bool getVsync()		 const { return mVsync; }
	void setVSync(const bool& lEnabled);
	S32  getFsaa()		 const { return mFsaa; }

    bool toggleFullScreen();

	void setScaleScreen(bool value) 	{mScaleScreen = value;}
	bool setScaleScreen() 	const {return mScaleScreen;}


		
};

#endif //_COBRASCREEN_H_
