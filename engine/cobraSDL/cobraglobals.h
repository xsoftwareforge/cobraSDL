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
// Desc  : Globals
//-----------------------------------------------------------------------------
#pragma once
#ifndef _COBRAGLOBALS_H_
#define _COBRAGLOBALS_H_

#include <math.h>


// #if !defined(COBRA_SDL2) && !defined(COBRA_SDL3)
// #define COBRA_SDL3
// #endif


// SDL 2 migration const
#ifndef COBRA_SDL3
#include "SDL2/SDL.h"
#define SDL_EVENT_QUIT  SDL_QUIT
#define SDL_EVENT_WINDOW_SHOWN  SDL_WINDOWEVENT_SHOWN
#define SDL_EVENT_WINDOW_HIDDEN SDL_WINDOWEVENT_HIDDEN
#define SDL_EVENT_WINDOW_FOCUS_GAINED SDL_WINDOWEVENT_FOCUS_GAINED
#define SDL_EVENT_WINDOW_FOCUS_LOST SDL_WINDOWEVENT_FOCUS_LOST
#define SDL_EVENT_WINDOW_MOUSE_ENTER SDL_WINDOWEVENT_ENTER
#define SDL_EVENT_WINDOW_MOUSE_LEAVE SDL_WINDOWEVENT_LEAVE
#define SDL_EVENT_WINDOW_RESIZED SDL_WINDOWEVENT_RESIZED
#define SDL_EVENT_MOUSE_MOTION SDL_MOUSEMOTION
#define SDL_EVENT_KEY_UP SDL_KEYUP
#define SDL_EVENT_KEY_DOWN SDL_KEYDOWN
#define SDL_EVENT_MOUSE_BUTTON_DOWN SDL_MOUSEBUTTONDOWN
#define SDL_EVENT_MOUSE_BUTTON_UP SDL_MOUSEBUTTONUP

#endif //SDL2


#undef  SAFE_DELETE
#define SAFE_DELETE(a) if( (a) != nullptr ) delete (a); (a) = nullptr;

#undef  SAFE_DELETE_ARRAY
#define SAFE_DELETE_ARRAY(a) if( (a) != nullptr ) delete [] (a); (a) = nullptr;

#undef  SAFE_DELETE_OBJECT
#define SAFE_DELETE_OBJECT(a) if( (a) != nullptr ) (a)->deleteObject(); (a) = nullptr;

#undef  SAFE_FREE
#define SAFE_FREE(a)   if( (a) != nullptr ) dFree (a); (a) = nullptr;

#define BIT(x) (1 << (x))           ///< Returns value with bit x set (2^x)

#if defined(_WIN32) || defined(__CYGWIN__)
#define FN_CDECL __cdecl
#else
#define FN_CDECL
#endif
//-------------------------------------- Basic Types...

typedef signed char        S8;      ///< Compiler independent Signed Char
typedef unsigned char      U8;      ///< Compiler independent Unsigned Char

typedef signed short       S16;     ///< Compiler independent Signed 16-bit short
typedef unsigned short     U16;     ///< Compiler independent Unsigned 16-bit short

typedef signed int         S32;     ///< Compiler independent Signed 32-bit integer
typedef unsigned int       U32;     ///< Compiler independent Unsigned 32-bit integer

typedef float              F32;     ///< Compiler independent 32-bit float
typedef double             F64;     ///< Compiler independent 64-bit float


//------------------------------------------------------------------------------
//------------------------------------- String Types

typedef char           UTF8;        ///< Compiler independent 8  bit Unicode encoded character
typedef unsigned short UTF16;       ///< Compiler independent 16 bit Unicode encoded character
typedef unsigned int   UTF32;       ///< Compiler independent 32 bit Unicode encoded character


//------------------------------------------------------------------------------
//------------------------------------- EnhancedTypes
struct Vertex {
    F32 position[3]; // X, Y, Z
    F32 texCoord[2]; // U, V
};
//-----

struct Color4F {
    F32 r,g,b,a;
};

//------------------------------------- Default Colors
const Color4F cl_White        = { 1.0f, 1.0f, 1.0f, 1.0f };
const Color4F cl_Black        = { 0.0f, 0.0f, 0.0f, 1.0f };
const Color4F cl_Red          = { 1.0f, 0.0f, 0.0f, 1.0f };
const Color4F cl_Green        = { 0.0f, 1.0f, 0.0f, 1.0f };
const Color4F cl_Blue         = { 0.0f, 0.0f, 1.0f, 1.0f };
const Color4F cl_Yellow       = { 1.0f, 1.0f, 0.0f, 1.0f };
const Color4F cl_Cyan         = { 0.0f, 1.0f, 1.0f, 1.0f };
const Color4F cl_Magenta      = { 1.0f, 0.0f, 1.0f, 1.0f };
const Color4F cl_Gray         = { 0.5f, 0.5f, 0.5f, 1.0f };
const Color4F cl_LightGray    = { 0.75f, 0.75f, 0.75f, 1.0f };
const Color4F cl_DarkGray     = { 0.25f, 0.25f, 0.25f, 1.0f };
const Color4F cl_Orange       = { 1.0f, 0.5f, 0.0f, 1.0f };
const Color4F cl_Purple       = { 0.5f, 0.0f, 0.5f, 1.0f };
const Color4F cl_Brown        = { 0.6f, 0.3f, 0.0f, 1.0f };
const Color4F cl_Lime         = { 0.75f, 1.0f, 0.0f, 1.0f };
const Color4F cl_Pink         = { 1.0f, 0.4f, 0.7f, 1.0f };




//-----
struct  Point2I{
    S32 x, y;
};

struct Point2F{
    F32 x, y;
};

struct Point3F {
    F32 x, y, z;

    F32 distSq(const Point3F& other) const {
        F32 dx = x - other.x;
        F32 dy = y - other.y;
        F32 dz = z - other.z;
        return dx*dx + dy*dy + dz*dz;
    }

    F32 lenSquared() const {
        return (x * x + y * y + z * z);
    }
    F32 len() const {
        return sqrt(x*x + y*y + z*z);
    }

    Point3F operator+(const Point3F& v) const { return {x + v.x, y + v.y, z + v.z}; }
    Point3F operator-(const Point3F& v) const { return {x - v.x, y - v.y, z - v.z}; }
};
//-----
struct RectF{
    F32 x, y, w, h;

    Point2F getPoint() const { return {x,y}; }
    Point2F getExtent() const { return { w, h };}
    bool pointInRect(const Point2F& pt) const {
        return (pt.x >= x && pt.x < x + w && pt.y >= y && pt.y < y + h);
    }
    F32 len_x() const { return w; }
    F32 len_y() const { return h; }
    bool isValidRect() const { return (w > 0 && h > 0); }
};

struct RectI{
    S32 x, y, w, h;
    Point2I getPoint() const { return {x,y}; }
    Point2I getExtent() const { return { w, h };}

    bool pointInRect(const Point2I& pt) const {
        return (pt.x >= x && pt.x < x + w && pt.y >= y && pt.y < y + h);
    }
    S32 len_x() const { return w; }
    S32 len_y() const { return h; }
    bool isValidRect() const { return (w > 0 && h > 0); }

};


//-------------------------------------- game parameter sructs


// Data Types
struct S_AppStatus
{
    bool Visible;
    bool Paused;
    bool MouseFocus;
    bool KeyboardFocus;
    S32  MouseX;
    S32  MouseY;
    Point2I RealMousePos;
};

struct S_Settings
{
    U32 ScreenWidth  = 800;
    U32	ScreenHeight = 600;
    bool FullScreen  = false;
    bool Vsync       = true;
    bool ScaleScreen = true;
    U32 Fsaa         = 0;
    double minDt        = 16.f;
    Point2I minWindowSize = { 320, 200 };
    const char* Caption;
    const char* Version;
    const char* IconFilename;
    const char* CursorFilename;
    S32 cursorHotSpotX = 0;
    S32 cursorHotSpotY = 0;
    bool useQuadTree    = false;
    RectI WorldBounds = { -2000, -2000, 4000, 4000 };

} ;


#endif //_COBRAGLOBALS_H_
