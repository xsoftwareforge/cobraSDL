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
// Desc  : Screen class handles SDL surface
//-----------------------------------------------------------------------------
#ifndef _COBRASCREEN_H_
#define _COBRASCREEN_H_

#include "cobraglobals.h"
#include "cobraTexture.h"

struct Mat4Simple { float m[16]; };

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
	GLuint mShaderProgram;
	GLuint mQuadVao;
	GLuint mQuadVbo;
	GLint  mUniformProj;
	GLint  mUniformModel;
    GLint  mUniformColor;
    Mat4Simple mProjMatrix;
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


	bool mSDLVideoFailed;
	Uint32 mScreenFlags;
	bool mGLReady;



public:
	CobraScreen(VideoMode lVM = VM_OPENGL2D);
	~CobraScreen();

	SDL_Window * getWindow() { return mWindow; }

	bool getVideoFailed() { return mSDLVideoFailed; }
	bool prepareMode(Uint32 lWidth, Uint32 lHeight, bool lFullScreen = false, bool lVsync = true, Uint32 lFsaa = 0);
	bool init();
	bool updateWindowSize(Uint32 lWidth, Uint32 lHeight);
	bool setCaption(const char* lCaption);
	bool setIcon(const char* lFilename);
	bool setCursor(const char* lFilename,  int hot_x = 0, int hot_y = 0);
	bool setupGLPipeline();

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
	Uint32  getFsaa()		 const { return mFsaa; }

    bool toggleFullScreen();

	void setScaleScreen(bool value) 	{mScaleScreen = value;}
	bool setScaleScreen() 	const {return mScaleScreen;}


	bool draw2DStretch(CobraTexture* img, Uint32 imgId,float x, float y, float z, Uint32 w, Uint32 h, float rot,
		bool flipX, bool flipY, F32 lAlpha = 0.1f, bool doBlend=false, bool setWhiteColor = true) ;
		
};

#endif //_COBRASCREEN_H_
