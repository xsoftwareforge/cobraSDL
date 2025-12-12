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
//-----------------------------------------------------------------------------
// Cobra Game Game Engine
//
// Author: T.Huehn (XXTH)
// Desc  : Texture Class
//-----------------------------------------------------------------------------
#ifndef _COBRATEXTURE_H_
#define _COBRATEXTURE_H_

#include "cobraglobals.h"
#ifdef COBRA_SDL3
	#include <SDL3/SDL.h>
	//#include <SDL3/SDL_opengl.h>
	#include <SDL3/SDL_opengles2.h>
#else
	#include <SDL2/SDL.h>
	#include <SDL2/SDL_opengl.h>
#endif

class CobraTexture
{
private:
	GLuint  mHandle;
	const char* mFileName;
    bool mLoaded;

    bool mUseAnisitropy;

   int mW;
   int mH;
   int mRows;
   int mCols;

protected:
public:
	CobraTexture();
	~CobraTexture();
	bool loadTexture(const char* filename, bool setColorKeyAtZeroPixel = false);
	void bindOpenGL(SDL_Surface* lSurface);
	GLuint getHandle() { return mHandle; }

    void setParts(int cols, int rows);
    int getCols() { return ( mCols ); }
    int getRows() { return ( mRows ); }
	int getWidth() const       { if (mLoaded) return(mW); else return -1; }
    int getHeight() const      { if (mLoaded) return(mH); else return -1; }

};

#endif //_COBRATEXTURE_H_
