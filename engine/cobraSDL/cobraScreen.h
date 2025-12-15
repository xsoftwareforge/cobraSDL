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
#ifndef _COBRASCREEN_H_
#define _COBRASCREEN_H_

#include "cobraglobals.h"
#include "cobraTexture.h"


struct DrawParams2D {
	CobraTexture* image = NULL;
	Uint32 imgId = 0;
	float x = 0.0f;
	float y = 0.0f;
	float z = 0.0f;
	Uint32 w = 0;
	Uint32 h = 0;
	float rot = 0.0f;
	bool flipX = false;
	bool flipY = false;
	float alpha = 0.1f;
	bool doBlend = false;
	Color4f color = {1.0f, 1.0f, 1.0f, 1.0f};
	float horizontalScrollSpeed = 0.f;
};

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
	Uint32  _mWidth;
	Uint32  _mHeight;
	Uint32  _mCenterX;
	Uint32  _mCenterY;
	Uint32  mColor_depth;
	bool mFullScreen;
	bool mVsync;
	bool mScaleScreen;
	float mScaleX, mScaleY;
	const char* mCaption;
	Uint32  mFsaa;
	Vector2i mMinWindowSize;


	bool mSDLVideoFailed;
	bool mShaderFailed;
	Uint32 mScreenFlags;

	// hackfest
	GLuint mDefaultShaderProgram;
	GLuint mVBO, mVAO, mEBO;
	GLuint mModelLoc, mProjLoc, mTintLoc, mAlphaLoc, mFlipLoc;
	GLint  mTexOffsetLoc, mTexSizeLoc ;
	GLint  mTimeLoc = 0;

	float mOrtho[16] = {0.0f}; // C++11 and later


public:
	CobraScreen(VideoMode lVM = VM_OPENGL2D);
	~CobraScreen();

	SDL_Window * getWindow() { return mWindow; }

	bool getVideoFailed() { return mSDLVideoFailed || mShaderFailed; }
	bool prepareMode(const S_Settings& lSettings );
	bool init();
	bool updateWindowSize(Uint32 lWidth, Uint32 lHeight);
	bool setCaption(const char* lCaption);
	bool setIcon(const char* lFilename);
	bool setCursor(const char* lFilename,  int hot_x = 0, int hot_y = 0);

	void setWidth(Uint32 value)  { _mWidth =  value; _mCenterX = (Uint32)(_mWidth/2.f); }
	void setHeight(Uint32 value) { _mHeight = value; _mCenterY = (Uint32)(_mHeight/2.f);}
	Uint32  getWidth()		 const { return _mWidth; }
	Uint32  getHeight()	 const { return _mHeight; }
	Uint32  getCenterX()	 const { return _mCenterX; }
	Uint32  getCenterY()	 const { return _mCenterY; }

	float   getScaleX() {return mScaleX;}
	float	getScaleY() {return mScaleY;}

	bool getFullScreen() const { return mFullScreen; }
	bool getVsync()		 const { return mVsync; }
	void setVSync(const bool& lEnabled);
	Uint32  getFsaa()		 const { return mFsaa; }

    bool toggleFullScreen();

	void setScaleScreen(bool value) 	{mScaleScreen = value;}
	bool setScaleScreen() 	const {return mScaleScreen;}


	bool loadDefaultShader();
	bool draw2D(const DrawParams2D& dp);

	//wrapper for draw2D with ugly call ... parameters got added and added over time
	bool uglyDraw2DStretch(
		CobraTexture* limg,
		const Uint32& limgId,
		const float& lx,
		const float& ly,
		const float& lz,
		const Uint32& lw,
		const Uint32& lh,
		const float& lrot,
		const bool& lflipX,
		const bool& lflipY,
		const F32& lAlpha = 0.1f,
		const bool& ldoBlend=false,
		const Color4f& lColor = { 1.0f, 1.0f, 1.0f, 1.0f }
	) ;
		
};

#endif //_COBRASCREEN_H_
