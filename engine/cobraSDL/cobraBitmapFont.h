//-----------------------------------------------------------------------------
// Cobra Game Game Engine
// Copyright (C) huehn-Software
//
// @Author  T.Huehn (XXTH)
// @Desc    simple bitmap font class
// @created 2024-12-05
//-----------------------------------------------------------------------------
#ifndef _COBRABITMAPFONT_H_
#define _COBRABITMAPFONT_H_

#include "cobraRenderObject.h"

class cobraBitmapFont : public cobraRenderObject
{
protected:
    int mStartChar, mEndChar;
    char  mCaption[256];
    int mCharWidth, mCharHeight;
    float mR,mG,mB,mA; //colors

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
    { }

    void setCaption(const char *szFormat, ...);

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


