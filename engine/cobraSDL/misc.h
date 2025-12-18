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
#pragma once
#ifndef _COBRA_MISC_H_
#define _COBRA_MISC_H_

#include <cassert>
#include <math.h>
#include <stdarg.h>

#include "cobraMath.h"
#include "errorlog.h"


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
//         glDebugMessageCallback(glDebugOutput, nullptr);
//         glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, nullptr, GL_TRUE);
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

	Log( "--------------- [OpenGL Debug Message] ---------------");
	Log( "Message: %s", message);
	Log( "Source: %x | Type: %x | Severity: %x", source, type, severity);
	Log( "------------------------------------------------------");

}


inline void checkGLError(const char* file, int line) {
    GLenum err = glGetError();
    while (err != GL_NO_ERROR) {
        Log( "[OpenGL Error] %s:%d GL Error Code: %d", file, line, err);
        err = glGetError(); // Clear all errors in the queue
    }
}


#endif
