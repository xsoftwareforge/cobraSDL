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
// stuct hint because i always forget this
// Example this is known           : Color4F foo = { 1.f, 1.f, 1.f, 1.f };
//         this i always forget ;) : Color4F bar = { .a = 0.7f }
//-----------------------------------------------------------------------------
#pragma once
#ifndef _COBRAGLOBALS_H_
#define _COBRAGLOBALS_H_

#include <math.h>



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


// For standard objects
template<typename T>
inline void SAFE_DELETE(T*& ptr) {
    if (ptr != nullptr) {
        delete ptr;
        ptr = nullptr;
    }
}

// template<typename T>
// inline void SAFE_DELETE_OBJECT(T*& ptr) {
//     if (ptr != nullptr) {
//         ptr->deleteObject();
//         ptr = nullptr;
//     }
// }

// For arrays (delete [])
template<typename T>
inline void SAFE_DELETE_ARRAY(T*& ptr) {
    if (ptr != nullptr) {
        delete[] ptr;
        ptr = nullptr;
    }
}

// For C-style allocations (malloc/free)
template<typename T>
inline void SAFE_FREE(T*& ptr) {
    if (ptr != nullptr) {
        free(ptr); // Or your custom dFree(ptr)
        ptr = nullptr;
    }
}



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
// replaced by Vertex2D
// struct Vertex {
//     F32 position[3]; // X, Y, Z
//     F32 texCoord[2]; // U, V
// };
//-----

struct Color4F {
    F32 r = 1.f;
    F32 g = 1.f;
    F32 b = 1.f;
    F32 a = 1.f;

    // Helper to create a color from a Hex integer (e.g., 0xFF5733)
    static Color4F FromHex(U32 hex) {
        Color4F c;
        // If the hex is > 0xFFFFFF, we assume it has Alpha (0xRRGGBBAA)
        if (hex > 0xFFFFFF) {
            c.r = ((hex >> 24) & 0xFF) / 255.0f;
            c.g = ((hex >> 16) & 0xFF) / 255.0f;
            c.b = ((hex >> 8)  & 0xFF) / 255.0f;
            c.a = (hex & 0xFF) / 255.0f;
        } else {
            // Otherwise assume standard RGB (0xRRGGBB)
            c.r = ((hex >> 16) & 0xFF) / 255.0f;
            c.g = ((hex >> 8)  & 0xFF) / 255.0f;
            c.b = (hex & 0xFF) / 255.0f;
            c.a = 1.0f;
        }
        return c;
    }

    // Converts the current float color back to a 32-bit Hex integer (0xRRGGBBAA)
    U32 toHex() const {
        U32 rr = static_cast<U32>(r * 255.0f + 0.5f);
        U32 gg = static_cast<U32>(g * 255.0f + 0.5f);
        U32 bb = static_cast<U32>(b * 255.0f + 0.5f);
        U32 aa = static_cast<U32>(a * 255.0f + 0.5f);

        // Bit-shift into the 0xRRGGBBAA pattern
        return (rr << 24) | (gg << 16) | (bb << 8) | aa;
    }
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

//------------------------------------- Some more Colors
const Color4F cl_Crimson      = { 0.86f, 0.08f, 0.24f, 1.0f }; // Modern Alert/Red
const Color4F cl_Emerald      = { 0.16f, 0.71f, 0.44f, 1.0f }; // Pleasant Success/Green
const Color4F cl_SkyBlue      = { 0.53f, 0.81f, 0.98f, 1.0f }; // UI Accent
const Color4F cl_Slate        = { 0.18f, 0.24f, 0.31f, 1.0f }; // Modern Dark Background
const Color4F cl_Gold         = { 1.00f, 0.84f, 0.00f, 1.0f }; // Pickups/Rare items
const Color4F cl_Transparent   = { 0.00f, 0.00f, 0.00f, 0.00f }; // Invisible/Default

const Color4F cl_Aquamarine   = { 0.50f, 1.00f, 0.83f, 1.0f }; // Tropical Water
const Color4F cl_Coral        = { 1.00f, 0.50f, 0.31f, 1.0f }; // Warm Reef color
const Color4F cl_DeepSea      = { 0.00f, 0.08f, 0.20f, 1.0f }; // Background Depths
const Color4F cl_Seafoam      = { 0.60f, 0.85f, 0.75f, 1.0f }; // Bubbles/Foam
const Color4F cl_Sand         = { 0.76f, 0.70f, 0.50f, 1.0f }; // Floor/Dirt
const Color4F cl_Kelp         = { 0.13f, 0.29f, 0.13f, 1.0f }; // Dark Underwater Plant

const Color4F cl_NeonPink     = { 1.00f, 0.00f, 0.50f, 1.0f }; // Physics Hitboxes
const Color4F cl_ElectricBlue = { 0.00f, 1.00f, 1.00f, 1.0f }; // Pathfinding nodes
const Color4F cl_AcidGreen    = { 0.50f, 1.00f, 0.00f, 1.0f }; // Collision triggers

const Color4F cl_Glass        = { 1.00f, 1.00f, 1.00f, 0.25f }; // Semi-transparent White
const Color4F cl_Shadow       = { 0.00f, 0.00f, 0.00f, 0.40f }; // Shadow Overlay
const Color4F cl_Ghost        = { 0.70f, 0.70f, 1.00f, 0.50f }; // Semi-transparent Blue




//------------------------------------- Points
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
//------------------------------------- Rects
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

//------------------------------------- Vertex2D for batch rendering
struct Vertex2D {
    Point3F pos;      // x, y, z
    Point2F uv;       // Final calculated UV (after offset/size/flip)
    Color4F color;    // uTint and uAlphaThreshold combined
    // Optional: float textureIndex; (If using Multi-texture batching)
};


//-------------------------------------- game parameter structs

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

const U32 DEFAULT_MAX_SPRITES = 4000;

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

    U32 maxSprites = DEFAULT_MAX_SPRITES; // this need to be set since we use Batchrendering

} ;


#endif //_COBRAGLOBALS_H_
