//-----------------------------------------------------------------------------
// Cobra Game Game Engine
// Copyright (C) huehn-Software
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
