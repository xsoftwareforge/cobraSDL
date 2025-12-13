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
//  CobraTexture
//-----------------------------------------------------------------------------

#include "cobraglobals.h"
#ifdef COBRA_SDL3
    #include <SDL3/SDL.h>
    #include <SDL3/SDL_opengl.h>
#else
    #include <SDL2/SDL.h>
    #include <SDL2/SDL_opengl.h>
#endif
#ifdef SDL_IMAGE
  #ifdef COBRA_SDL3
    #include <SDL3/SDL_image.h>
  #else
    #include <SDL2/SDL_image.h>
  #endif
#endif
#include "cobraglobals.h"
#include "cobraTexture.h"
#include "errorlog.h"

// use SDL loader (defined in cobraScreen.cpp)
extern PFNGLGENERATEMIPMAPPROC pglGenerateMipmap;

//------------------------------------------------------------------------------
//constructor
CobraTexture::CobraTexture(void) {
  mHandle = 0;
  mLoaded = false;
  mRows = 1;
  mCols = 1;

  mUseAnisitropy = true;

}

//destructor
CobraTexture::~CobraTexture(void) {
	if (mLoaded) {
	   glDeleteTextures(1, &mHandle);
	   mHandle = 0;
	   mLoaded = false;
	}
}


//------------------------------------------------------------------------------
#ifdef COBRA_SDL3
bool CobraTexture::loadTexture(const char* filename, bool setColorKeyAtZeroPixel) {

#ifdef SDL_IMAGE
	SDL_Surface* lSurface = IMG_Load(filename);
#else
    SDL_Surface* lSurface = SDL_LoadBMP(filename);
#endif
	if (!lSurface) {
		return false;
	}

	mFileName=filename;
    mW = lSurface->w;
    mH = lSurface->h;

	if (setColorKeyAtZeroPixel)
    {
      // make sure it's RGBA!
      // so i create a dummySurface with SDL_PIXELFORMAT_RGBA32
      SDL_Surface * dummySurface = SDL_CreateSurface(mW,mH, SDL_PIXELFORMAT_RGBA32);
      SDL_Rect dummyRect;  dummyRect.x = 0; dummyRect.y=0; dummyRect.w = mW; dummyRect.h = mH;
      SDL_BlitSurface(lSurface, &dummyRect, dummySurface, &dummyRect);

      //set color key for pixel at 0,0
      Uint8 red,green,blue,alpha;
      Uint8 r,g,b,a;

      //SDL_SetSurfaceColorKey does not work like i want, so make it the hardcore way
      if (SDL_ReadSurfacePixel(dummySurface, 0, 0, &red, &green, &blue, &alpha))
      {
        Log("setColorKeyAtZeroPixel - file:%s, pixel 0,0 is: %d, %d, %d, %d", filename, red, green, blue, alpha);
        for (int x = 0; x < mW; x++)
          for (int y = 0; y < mH; y++)
          {
            if (SDL_ReadSurfacePixel(dummySurface, x, y, &r, &g, &b, &a))
            {
              if (r==red &&  g==green && b==blue) {
                SDL_WriteSurfacePixel(dummySurface, x, y, 255, 255, 255, 0);
              }
            }
          }
      }
      bindOpenGL(dummySurface);
      SDL_DestroySurface(dummySurface);
    } else {
      bindOpenGL(lSurface);
    }

    SDL_DestroySurface(lSurface);

	mLoaded = true;
	return true;
}
#else //SDL2 ---------------------------------------------
bool CobraTexture::loadTexture(const char* filename, bool setColorKeyAtZeroPixel) {

#ifdef SDL_IMAGE
	SDL_Surface* lSurface = IMG_Load(filename);
#else
    SDL_Surface* lSurface = SDL_LoadBMP(filename);
#endif
	if (!lSurface) {
		return false;
	}

	mFileName=filename;
    mW = lSurface->w;
    mH = lSurface->h;

	if (setColorKeyAtZeroPixel)
    {
      Log("setColorKeyAtZeroPixel not implemented in SDL2 !!!!!");
      bindOpenGL(lSurface);
    } else {
      bindOpenGL(lSurface);
    }

    SDL_FreeSurface(lSurface);

	mLoaded = true;
	return true;
}

#endif
//------------------------------------------------------------------------------
void CobraTexture::bindOpenGL(SDL_Surface* lSurface)
{

	if (!lSurface) {
		// loadTexture(mFileName);
		Log("CobraTexture::bindOpenGL - Invalid Surface !");
		
		return;
	}

    glPixelStorei(GL_UNPACK_ALIGNMENT,4);
    glGenTextures(1, &mHandle);
    glBindTexture(GL_TEXTURE_2D, getHandle());



    // set texture filtering parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    //see also https://stackoverflow.com/questions/55949751/how-do-i-get-anisotropic-filtering-extensions-to-work
    if (mUseAnisitropy) {
      GLfloat value, max_anisotropy = 8.0f; // don't exceed this value... --- XXTH why ?
      glGetFloatv(GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT, & value);

      value = (value > max_anisotropy) ? max_anisotropy : value;
      // optional anisotropy when available
    }
    //<< anisotropic

#ifdef COBRA_SDL3
    const SDL_PixelFormatDetails * pixelFormatDetails = SDL_GetPixelFormatDetails(lSurface->format);
#else
    const SDL_PixelFormat *pixelFormatDetails = lSurface->format;
#endif
    // BGR OR RGB =>
    int lFormat = 0;
    int lBytes  = 0;

    if (pixelFormatDetails->Amask) {
      lBytes = 4;
      if (pixelFormatDetails->Rmask == 0x000000ff)
        lFormat = GL_RGBA;
      else
        lFormat = GL_BGRA;
    } else {
      lBytes = 3;
      if (pixelFormatDetails->Rmask == 0x000000ff)
        lFormat = GL_RGB;
      else
        lFormat = GL_BGR;
    }

    glTexImage2D(GL_TEXTURE_2D, 0, lBytes == 4 ? GL_RGBA : GL_RGB, lSurface->w, lSurface->h, 0, lFormat, GL_UNSIGNED_BYTE, lSurface->pixels);
    if (pglGenerateMipmap)
        pglGenerateMipmap(GL_TEXTURE_2D);


   if (!getHandle())
   {
     Log("Failed to bind OpenGL Texture:%s\n", mFileName);
   }

}
//------------------------------------------------------------------------------
void CobraTexture::setParts(int cols, int rows) {

   if (cols <1 || rows < 1 ) return;
   mCols = cols;
   mRows = rows;

}
