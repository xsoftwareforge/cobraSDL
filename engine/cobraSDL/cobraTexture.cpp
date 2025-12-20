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
#include "cobraGL.h"

#ifdef __EMSCRIPTEN__
	#include <emscripten.h>
	#include <emscripten/em_js.h>
#endif

#ifdef COBRA_SDL3
	#include <SDL3/SDL.h>
#else
	#include <SDL2/SDL.h>
#endif
#ifdef SDL_IMAGE
  #ifdef COBRA_SDL3
    #include <SDL3/SDL_image.h>
  #else
    #include <SDL2/SDL_image.h>
  #endif
#endif

#include <vector>
#include "cobraglobals.h"
#include "cobraTexture.h"
#include "errorlog.h"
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
void CobraTexture::setSize( const int& lW, const int& lH )
{
  mW = lW;
  mH = lH;
  mTexSize = { (float)mW,  (float)mH };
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

  mFileName = filename;
  mW = lSurface->w;
  mH = lSurface->h;

  SDL_Surface* finalSurface = nullptr;

  if (setColorKeyAtZeroPixel) {
    // 1. Get the color components of the pixel at (0,0)
    Uint8 r, g, b, a;
    if (SDL_ReadSurfacePixel(lSurface, 0, 0, &r, &g, &b, &a)) {
      // 2. Map those components to a key compatible with the surface's format
      Uint32 key = SDL_MapSurfaceRGB(lSurface, r, g, b);

      // 3. Set the color key. This defines which color should be transparent.
      SDL_SetSurfaceColorKey(lSurface, true, key);
    }

    // 4. Convert to RGBA32.
    // SDL_ConvertSurface handles the transparency logic for you:
    // Any pixel matching the color key is automatically assigned Alpha 0.
    finalSurface = SDL_ConvertSurface(lSurface, SDL_PIXELFORMAT_RGBA32);
  } else {
    // Just convert to a standard format for OpenGL even without a color key
    finalSurface = SDL_ConvertSurface(lSurface, SDL_PIXELFORMAT_RGBA32);
  }

  if (finalSurface) {
    bindOpenGL(finalSurface);
    SDL_DestroySurface(finalSurface);
  }

  SDL_DestroySurface(lSurface);
  mLoaded = true;
  return true;
}

// bool CobraTexture::loadTexture(const char* filename, bool setColorKeyAtZeroPixel) {
//
// #ifdef SDL_IMAGE
// 	SDL_Surface* lSurface = IMG_Load(filename);
// #else
//     SDL_Surface* lSurface = SDL_LoadBMP(filename);
// #endif
// 	if (!lSurface) {
// 		return false;
// 	}
//
// 	mFileName=filename;
//     mW = lSurface->w;
//     mH = lSurface->h;
//
// 	if (setColorKeyAtZeroPixel)
//     {
//       // make sure it's RGBA!
//       // so i create a dummySurface with SDL_PIXELFORMAT_RGBA32
//       SDL_Surface * dummySurface = SDL_CreateSurface(mW,mH, SDL_PIXELFORMAT_RGBA32);
//       SDL_Rect dummyRect;  dummyRect.x = 0; dummyRect.y=0; dummyRect.w = mW; dummyRect.h = mH;
//       SDL_BlitSurface(lSurface, &dummyRect, dummySurface, &dummyRect);
//
//       //set color key for pixel at 0,0
//       Uint8 red,green,blue,alpha;
//       Uint8 r,g,b,a;
//
//       //SDL_SetSurfaceColorKey does not work like i want, so make it the hardcore way
//       if (SDL_ReadSurfacePixel(dummySurface, 0, 0, &red, &green, &blue, &alpha))
//       {
//         dLog("setColorKeyAtZeroPixel - file:%s, pixel 0,0 is: %d, %d, %d, %d", filename, red, green, blue, alpha);
//         for (int x = 0; x < mW; x++)
//           for (int y = 0; y < mH; y++)
//           {
//             if (SDL_ReadSurfacePixel(dummySurface, x, y, &r, &g, &b, &a))
//             {
//               if (r==red &&  g==green && b==blue) {
//                 SDL_WriteSurfacePixel(dummySurface, x, y, 255, 255, 255, 0);
//               }
//             }
//           }
//       }
//       bindOpenGL(dummySurface);
//       SDL_DestroySurface(dummySurface);
//     } else {
//       bindOpenGL(lSurface);
//     }
//
//     SDL_DestroySurface(lSurface);
//
// 	mLoaded = true;
// 	return true;
// }
#else //SDL2 ---------------------------------------------
bool CobraTexture::loadTexture(const char* filename, bool setColorKeyAtZeroPixel) {
  #ifdef SDL_IMAGE
  SDL_Surface* lSurface = IMG_Load(filename);
  #else
  SDL_Surface* lSurface = SDL_LoadBMP(filename);
  #endif

  if (!lSurface) return false;

  mFileName = filename;
  mW = lSurface->w;
  mH = lSurface->h;

  SDL_Surface* finalSurface = nullptr;

  if (setColorKeyAtZeroPixel) {
    // 1. Get the raw pixel value at (0,0) based on surface bit-depth
    Uint32 key = 0;
    int bpp = lSurface->format->BytesPerPixel;
    Uint8 *p = (Uint8 *)lSurface->pixels;

    switch(bpp) {
      case 1: key = *p; break;
      case 2: key = *(Uint16 *)p; break;
      case 3:
        if (SDL_BYTEORDER == SDL_BIG_ENDIAN)
          key = p[0] << 16 | p[1] << 8 | p[2];
      else
        key = p[0] | p[1] << 8 | p[2] << 16;
      break;
      case 4: key = *(Uint32 *)p; break;
    }

    // 2. Set the color key on the source surface
    SDL_SetColorKey(lSurface, SDL_TRUE, key);

    // 3. Convert to RGBA32. SDL will automatically turn the color 'key'
    // into Alpha 0 (transparent) during this conversion.
    finalSurface = SDL_ConvertSurfaceFormat(lSurface, SDL_PIXELFORMAT_RGBA32, 0);
  } else {
    finalSurface = SDL_ConvertSurfaceFormat(lSurface, SDL_PIXELFORMAT_RGBA32, 0);
  }

  if (finalSurface) {
    bindOpenGL(finalSurface);
    SDL_FreeSurface(finalSurface); // SDL2 uses SDL_FreeSurface instead of Destroy
  }

  SDL_FreeSurface(lSurface);
  mLoaded = true;
  return true;
}

// bool CobraTexture::loadTexture(const char* filename, bool setColorKeyAtZeroPixel) {
//
// #ifdef SDL_IMAGE
// 	SDL_Surface* lSurface = IMG_Load(filename);
// #else
//     SDL_Surface* lSurface = SDL_LoadBMP(filename);
// #endif
// 	if (!lSurface) {
// 		return false;
// 	}
//
// 	mFileName=filename;
//     mW = lSurface->w;
//     mH = lSurface->h;
//
// 	if (setColorKeyAtZeroPixel)
//     {
//       dLog("setColorKeyAtZeroPixel not implemented in SDL2 !!!!!");
//       bindOpenGL(lSurface);
//     } else {
//       bindOpenGL(lSurface);
//     }
//
//     SDL_FreeSurface(lSurface);
//
// 	mLoaded = true;
// 	return true;
// }

#endif
//------------------------------------------------------------------------------
void CobraTexture::bindOpenGL(SDL_Surface* lSurface)
{
  if (!lSurface) {
    Log("CobraTexture::bindOpenGL - Invalid Surface !");
    return;
  }


#ifdef COBRA_SDL3
  SDL_Surface* formattedSurface = SDL_ConvertSurface(lSurface, SDL_PIXELFORMAT_RGBA32);
#else  //SDL2
  SDL_Surface* formattedSurface = SDL_ConvertSurfaceFormat(lSurface, SDL_PIXELFORMAT_RGBA32, 0);
#endif
  if (!formattedSurface) {
    Log("Failed to convert surface for OpenGL upload");
    return;
  }

  glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
  glGenTextures(1, &mHandle);
  glBindTexture(GL_TEXTURE_2D, mHandle);

  // Set texture filtering
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

#ifndef __EMSCRIPTEN__
  if (mUseAnisitropy) {
    GLfloat max_anisotropy;
    glGetFloatv(GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT, &max_anisotropy);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, (max_anisotropy > 8.0f) ? 8.0f : max_anisotropy);
  }
#endif

  // Upload using standard WebGL formats
  // internalFormat: GL_RGBA8, format: GL_RGBA
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8,
               formattedSurface->w, formattedSurface->h,
                 0, GL_RGBA, GL_UNSIGNED_BYTE, formattedSurface->pixels);

               glGenerateMipmap(GL_TEXTURE_2D);

              // Clean up the converted surface
               #ifdef COBRA_SDL3
                  SDL_DestroySurface(formattedSurface);
               #else  //SDL2
                  SDL_FreeSurface(formattedSurface);
               #endif


               if (mHandle == 0) {
                 Log("Failed to bind OpenGL Texture: %s", mFileName);
               }
}

// pre __EMSCRIPTEN__ ==>
// void CobraTexture::bindOpenGL(SDL_Surface* lSurface)
// {
//
// 	if (!lSurface) {
// 		// loadTexture(mFileName);
// 		Log("CobraTexture::bindOpenGL - Invalid Surface !");
//
// 		return;
// 	}
//
//     glPixelStorei(GL_UNPACK_ALIGNMENT,4);
//     glGenTextures(1, &mHandle);
//     glBindTexture(GL_TEXTURE_2D, getHandle());
//
//
//
//     // set texture filtering parameters
//     glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
//     glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
//
//     // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
//     glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
//     glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
//
//     //see also https://stackoverflow.com/questions/55949751/how-do-i-get-anisotropic-filtering-extensions-to-work
// #ifndef __EMSCRIPTEN__
//     if (mUseAnisitropy) {
//       GLfloat value, max_anisotropy = 8.0f; // don't exceed this value... --- XXTH why ?
//       glGetFloatv(GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT, & value);
//
//       value = (value > max_anisotropy) ? max_anisotropy : value;
//       glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAX_ANISOTROPY_EXT, value);
//     }
//     //<< anisotropic
// #endif
//
//     #ifdef COBRA_SDL3
//     // SDL_PixelFormatDetails *pixelFormatDetails = SDL_GetPixelFormatDetails(lSurface->format);
//     const SDL_PixelFormatDetails *pixelFormatDetails = SDL_GetPixelFormatDetails(lSurface->format);
//
//     #else
//     SDL_PixelFormat *pixelFormatDetails = lSurface->format;
//     #endif
//
//     // BGR OR RGB =>
//     int lSourceFormat = 0;
//     int lInternalFormat = 0; // The NEW variable for the OpenGL internal format
//
//     if (pixelFormatDetails->Amask) {
//       lInternalFormat = GL_RGBA8; // maybe better use GL_SRGB8_ALPHA8 ?!
//       if (pixelFormatDetails->Rmask == 0x000000ff) {
//         lSourceFormat = GL_RGBA;
//       } else {
//         lSourceFormat = GL_BGRA;
//       }
//     } else {
//       lInternalFormat = GL_RGB8; // Use GL_RGB8 for modern OGL
//       if (pixelFormatDetails->Rmask == 0x000000ff) {
//         lSourceFormat = GL_RGB;
//       } else {
//         lSourceFormat = GL_BGR;
//       }
//     }
//
//     // Now pass the correct formats to OpenGL
//     glTexImage2D( GL_TEXTURE_2D, 0, lInternalFormat,        // Parameter 3 (Internal Format): GL_RGBA8/GL_RGB8
//                   lSurface->w,lSurface->h,
//                   0,lSourceFormat,          // Parameter 6 (Source Format): GL_RGBA/GL_BGRA
//                   GL_UNSIGNED_BYTE, lSurface->pixels
//     );
//     // Tell the GPU to generate the rest of the levels instantly
//     glGenerateMipmap(GL_TEXTURE_2D);
//
//
//    if (!getHandle())
//    {
//      Log("Failed to bind OpenGL Texture:%s", mFileName);
//    }
//
// }
//------------------------------------------------------------------------------
void CobraTexture::setParts(const int& cols, const int& rows) {

   if (cols <1 || rows < 1 ) return;
   mCols = cols;
   mRows = rows;

   // update mTexSize
   mTexSize =  { 1 / (float) mCols , 1 / (float) mRows };

   // clear the list
   std::vector<Point2F>().swap(mTexturePosition);

   // fill the list
   int maxCells =  mCols * mRows;
   int lImgId = 0;
   Point2F position = { 0.f, 0.f };

   for ( lImgId = 0;  lImgId < maxCells ; lImgId++ )
   {

     int aColIdx = lImgId  % mCols;
     int aRowIdx = lImgId  / mCols;

     position.x = (float)aColIdx * mTexSize.x;
     position.y = (float)aRowIdx * mTexSize.y;

     mTexturePosition.push_back( position );
   }



}
//------------------------------------------------------------------------------
bool CobraTexture::getTextureRectById( Uint32 lImgId, Point2F& position, Point2F& size )
{
  position = { 0.f, 0.f };
  size = mTexSize;

  //we have no parts, return here
  if (mCols == 1 && mRows == 1)
  {
    return true;
  }


  lImgId =  lImgId % mTexturePosition.size() ; //failsave imgid
  position = mTexturePosition.at(lImgId);
  return true;

  // moved to setParts and mTexturePosition
  // int maxCells =  mCols * mRows;
  // lImgId =  lImgId % maxCells ; //failsave imgid
  //
  // int aColIdx = lImgId  % mCols;
  // int aRowIdx = lImgId  / mCols;
  //
  // position.x = (float)aColIdx * mTexSize.x;
  // position.y = (float)aRowIdx * mTexSize.y;

}
//------------------------------------------------------------------------------
void CobraTexture::setManual(GLuint handle, int w, int h)
{
  if (mLoaded && mHandle != 0) {
    glDeleteTextures(1, &mHandle);
  }
  mHandle = handle;
  mW = w;
  mH = h;
  mTexSize = { (float)w, (float)h };
  mLoaded = true; // Prevents the destructor from being confused
}
