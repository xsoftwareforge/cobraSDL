//-----------------------------------------------------------------------------
// Copyright (c) 2024 Ohmtal Game Studio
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
#include "cobraBitmapFont.h"

#ifdef COBRA_SDL3
	#include <SDL3/SDL.h>
    #include <SDL3/SDL_opengl.h>
#else
	#include <SDL2/SDL.h>
	#include <SDL2/SDL_opengl.h>
#endif
#include <stdio.h>

void cobraBitmapFont::setCaption(const char *szFormat, ...)
{
	va_list Arg;
	va_start(Arg,szFormat);
	vsnprintf(mCaption, sizeof(mCaption), szFormat, Arg);
	mCaption[sizeof(mCaption) - 1] = '\0';
	va_end(Arg);
}


void cobraBitmapFont::Draw()
{
    int x = getX();
    int y = getY();

    int lTextlen = strlen(mCaption);
    int lTextWidth =  lTextlen * mCharWidth;
    if ( mAlign == FontAlign_Center ) {
        x -= int(lTextWidth / 2);
    }
    else
    if ( mAlign == FontAlign_Right ) {
        x -= lTextWidth;
    }


    for (size_t i = 0; i < lTextlen; i++)
    {
        glColor4f( mR,mG,mB,mA); //FIXME old openGL !!
        getScreen()->draw2DStretch(
            getTexture() ,
            char(mCaption[i])-mStartChar,
            x, y,
            getLayer(),
            mCharWidth , mCharHeight,
            0, false, false, 0.1f, true, false);
        x += mCharWidth;
    }
}
