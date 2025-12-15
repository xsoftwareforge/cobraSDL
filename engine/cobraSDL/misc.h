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

#ifndef _COBRA_MISC_H_
#define _COBRA_MISC_H_

#include <cassert>
#include <math.h>
#include <stdarg.h>



extern float gFrameTime;
extern float gGameTime;

inline float getFrameTime() {
	return gFrameTime;
}
inline float getGameTime() {
	return gGameTime;
}

//----------------------------------------------------------------------------
//  OpenGL Debug
//----------------------------------------------------------------------------
// 1. Ensure APIENTRY is defined (standard for OpenGL callbacks)
// HOWTO:
//     // Enable it after glewInit()
//     if (glDebugMessageCallback) {
//         glEnable(GL_DEBUG_OUTPUT);
//         glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS); // Ensures error is reported exactly when it happens
//         glDebugMessageCallback(glDebugOutput, NULL);
//         glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, NULL, GL_TRUE);
//     }
#ifndef APIENTRY
#ifdef _WIN32
#define APIENTRY __stdcall
#else
#define APIENTRY
#endif
#endif

inline void APIENTRY glDebugOutput(GLenum source, GLenum type, GLuint id, GLenum severity,
							GLsizei length, const GLchar* message, const void* userParam) {
	// Ignore non-significant error codes
	if(id == 131169 || id == 131185 || id == 131218 || id == 131204) return;

	Log( "--------------- [OpenGL Debug Message] ---------------\n");
	Log( "Message: %s\n", message);
	Log( "Source: %x | Type: %x | Severity: %x\n", source, type, severity);
	Log( "------------------------------------------------------\n");

}


inline void checkGLError(const char* file, int line) {
    GLenum err = glGetError();
    while (err != GL_NO_ERROR) {
        Log( "[OpenGL Error] %s:%d GL Error Code: %d\n", file, line, err);
        err = glGetError(); // Clear all errors in the queue
    }
}
//----------------------------------------------------------------------------
//  Math function for createOrthoMatrix
//----------------------------------------------------------------------------


// Creates a matrix that maps 0-800 pixels to OpenGL space
inline void createOrthoMatrix(float left, float right, float bottom, float top, float near, float far, float* m) {
	for(int i = 0; i < 16; i++) m[i] = 0.0f;
	m[0]  = 2.0f / (right - left);
	m[5]  = 2.0f / (top - bottom);
	m[10] = -2.0f / (far - near);
	m[12] = -(right + left) / (right - left);
	m[13] = -(top + bottom) / (top - bottom);
	m[14] = -(far + near) / (far - near);
	m[15] = 1.0f;
}

// Handles your rotation and position
inline void calculateModelMatrix(float x, float y, float z, float angleDeg, float scaleX, float scaleY, float* m) {
	float rad = angleDeg * 3.14159265f / 180.0f;
	float s = sinf(rad);
	float c = cosf(rad);

	for(int i = 0; i < 16; i++) m[i] = 0.0f;
	// Column 0
	m[0] = c * scaleX;
	m[1] = s * scaleX;
	// Column 1
	m[4] = -s * scaleY;
	m[5] = c * scaleY;
	// Column 2 & 3
	m[10] = 1.0f;
	m[12] = x;    // Translation X (in pixels)
	m[13] = y;    // Translation Y (in pixels)
	m[14] = z;   // ADDED: Use the Z-coordinate here
	m[15] = 1.0f;
}


//----------------------------------------------------------------------------
//  some random number functions.
//----------------------------------------------------------------------------

//returns a random integer between x and y
inline int   RandInt(int x,int y)
{
  assert(y>=x && "<RandInt>: y is less than x");
  return rand()%(y-x+1)+x;
}

//returns a random double between zero and 1
inline double RandFloat()      {return ((rand())/(RAND_MAX+1.0));}

inline double RandInRange(double x, double y)
{
  return x + RandFloat()*(y-x);
}

//returns a random bool
inline bool   RandBool()
{
  if (RandFloat() > 0.5)
	  return true;
  else
	  return false;
}

//returns a random double in the range -1 < n < 1
inline double RandomClamped()    {return RandFloat() - RandFloat();}


//returns a random number with a normal distribution. See method at
//http://www.taygeta.com/random/gaussian.html
inline double RandGaussian(double mean = 0.0, double standard_deviation = 1.0)
{				        
	double x1, x2, w, y1;
	static double y2;
	static int use_last = 0;

	if (use_last)		        /* use value from previous call */
	{
		y1 = y2;
		use_last = 0;
	}
	else
	{
		do 
    {
			x1 = 2.0 * RandFloat() - 1.0;
			x2 = 2.0 * RandFloat() - 1.0;
			w = x1 * x1 + x2 * x2;
		}
    while ( w >= 1.0 );

		w = sqrt( (-2.0 * log( w ) ) / w );
		y1 = x1 * w;
		y2 = x2 * w;
		use_last = 1;
	}

	return( mean + y1 * standard_deviation );
}

#endif
