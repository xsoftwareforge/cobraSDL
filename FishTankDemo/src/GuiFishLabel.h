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
