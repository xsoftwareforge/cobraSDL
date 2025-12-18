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

#ifndef _COBRAGLOBALS_H_
#define _COBRAGLOBALS_H_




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
#define SAFE_DELETE(a) if( (a) != NULL ) delete (a); (a) = NULL;

#undef  SAFE_DELETE_ARRAY
#define SAFE_DELETE_ARRAY(a) if( (a) != NULL ) delete [] (a); (a) = NULL;

#undef  SAFE_DELETE_OBJECT
#define SAFE_DELETE_OBJECT(a) if( (a) != NULL ) (a)->deleteObject(); (a) = NULL;

#undef  SAFE_FREE
#define SAFE_FREE(a)   if( (a) != NULL ) dFree (a); (a) = NULL;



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
typedef struct {
    F32 position[3]; // X, Y, Z
    F32 texCoord[2]; // U, V
} Vertex;

typedef struct {
    F32 r,g,b,a;
} Color4f;

typedef struct {
    S32 x, y;
} Vector2i;

typedef struct {
    F32 x, y;
} Vector2f;

typedef struct {
    F32 x, y, w, h;
} Rectf;

typedef struct {
    S32 x, y, w, h;
} Recti;


typedef struct {
    F32 x, y, z;
} Vector3f;

//-------------------------------------- game parameter sructs


// Data Types
typedef struct
{
    bool Visible;
    bool Paused;
    bool MouseFocus;
    bool KeyboardFocus;
    S32  MouseX;
    S32  MouseY;
    Vector2i RealMousePos;
}
S_AppStatus;

struct S_Settings
{
    U32 ScreenWidth  = 800;
    U32	ScreenHeight = 600;
    bool FullScreen  = false;
    bool Vsync       = true;
    bool ScaleScreen = true;
    U32 Fsaa         = 0;
    double minDt        = 16.f;
    Vector2i minWindowSize = { 320, 200 };
    const char* Caption;
    const char* Version;
    const char* IconFilename;
    const char* CursorFilename;
    S32 cursorHotSpotX = 0;
    S32 cursorHotSpotY = 0;
    bool useQuadTree    = false;
    Recti WorldBounds = { -2000, -2000, 4000, 4000 };

} ;


#endif //_COBRAGLOBALS_H_
