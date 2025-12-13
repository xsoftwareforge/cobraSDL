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
// Cobra Game Game Engine
//
// @Author  T.Huehn (XXTH)
// @Desc    simple bitmap font class
// @created 2024-12-05
//-----------------------------------------------------------------------------
#ifndef _COBRABITMAPFONT_H_
#define _COBRABITMAPFONT_H_

#include "cobraRenderObject.h"

enum FontAlign {
    FontAlign_Left,
    FontAlign_Center,
    FontAlign_Right
};

class cobraBitmapFont : public cobraRenderObject
{
protected:
    int mStartChar, mEndChar;
    char  mCaption[256];
    int mCharWidth, mCharHeight;
    float mR,mG,mB,mA; //colors
    FontAlign mAlign;

public:
    cobraBitmapFont(CobraTexture* lTex,
                    CobraScreen* lScreen,
                    int lStartChar = 32,
                    int lEndChar=127)
    : cobraRenderObject(lTex, lScreen)
    , mStartChar(lStartChar)
    , mEndChar(lEndChar)
    , mCharWidth(16)
    , mCharHeight(32)
    , mR(1.f)
    , mG(1.f)
    , mB(1.f)
    , mA(1.f)
    , mAlign(FontAlign_Left)
    { }

    void setCaption(const char *szFormat, ...);

    void setAlign(FontAlign lAlign) { mAlign = lAlign; };
    FontAlign getAlign() { return mAlign; };

    void setCharSize(int w, int h)
    {
        mCharWidth  = w;
        mCharHeight = h;
    }
    int getCharHeight() { return mCharHeight; }
    int getCharWidth() { return mCharWidth;}


    void setColor( float r, float g, float b, float a)
    {
        mR = r;
        mG = g;
        mB = b;
        mA = a;
    }

    void set(
        const char* lCaption,
        int x, int y,
        int charW, int charH,
        float r = 1.f, float g=1.f, float b=1.f, float a=1.f
    )
    {
        setCaption(lCaption);
        setPos(x,y);
        setCharSize(charW, charH);
        setColor(r,g,b,a);
    }


    virtual void Draw();


}; //class cobraBitmapFont


#endif //_COBRABITMAPFONT_H_


