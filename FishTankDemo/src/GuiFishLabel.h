//-----------------------------------------------------------------------------
// Copyright (c) 2012..2024 Ohmtal Game Studio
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
#ifndef _GUIFISHLABEL_H_
#define _GUIFISHLABEL_H_
#include "cobraSDL/cobraMain.h"
#include "globals.h"

class GuiFishLabel : public cobraBitmapFont
{
	typedef cobraBitmapFont Parent;
private:
	CobraTexture* mFishTexture;
public:

	GuiFishLabel(CobraTexture* lFishTex, CobraTexture* lFontTex, CobraScreen* lScreen)
		:cobraBitmapFont(lFontTex, lScreen)
	{
        mFishTexture = lFishTex;
	}


	virtual void Draw() override
	{
		Parent::Draw();
       // mScreen->draw2DStretch(mTexture , mFrame, mX,mY,mLayer,mWidth, mHeight,mRotation,mFlipX,mFlipY);
        getScreen()->draw2DStretch(mFishTexture ,0, getX(),getY(),getLayer(),getCharHeight(), getCharHeight(), 0,false,false);

	}

};
#endif //_GUIFISHLABEL_H_
