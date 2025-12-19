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
#ifndef _MYFISH_H_
#define _MYFISH_H_
#include "cobraSDL/cobraMain.h"
#include "globals.h"

class myFish : public cobraRenderObject
{
	typedef cobraRenderObject Parent;
private:
	// cobraBitmapFont* mLabel;
public:
	int mFishType;


	myFish(CobraTexture* lTex, CobraTexture* lFontTex, CobraScreen* lScreen, int lFishType)
		:cobraRenderObject(lTex, lScreen, 0,3)
	{

		mFishType = lFishType;

		setX((float)RandInt(0,lScreen->getWidth() ));
		setY((float)RandInt(30,lScreen->getHeight()-80));


		setWidth(lTex->getWidth()/8);
		setHeight(lTex->getHeight()/8);
		// to vary for batch rendering: setLayer((float)RandInRange(0.f, 0.11f));
		float randomLayer = (float)RandInRange(0, 10) / 10.0f;
		setLayer(randomLayer);

		if (RandInt(0,1) == 0)
			setFlipX(false);
		else
			setFlipX(true);

		setSpeed ((float)RandInRange(0.01f, 0.06f));

#ifdef COBRA_DEBUG //this sucks on webGL
		Log("Fish (%d) x:%f, y:%f speed:%f",mFishType,  getX(),getY(),getSpeed());
#endif

		setAnimationDelay(250);

		// mLabel = new cobraBitmapFont(lFontTex, lScreen);
		// mLabel->setCharSize(13,28);
		// mLabel->setColor(1.f,1.f,1.f,1.f);
		// mLabel->setCaption("%d", mFishType);


	}

	virtual void Update(const double& dt) override
	{
		Parent::Update(dt);

		// 1. Use local variables to avoid multiple getter calls
		float currentX = getX();
		bool isFlipped = getFlipX();
		float speed = getSpeed() * static_cast<float>(dt);
		float screenWidth = static_cast<float>(getScreen()->getWidth());

		// 2. Consolidate movement logic
		currentX += (isFlipped ? -speed : speed);
		setX(currentX);

		// 3. Unified boundary check
		bool outLeft = (isFlipped && currentX < -100.0f);
		bool outRight = (!isFlipped && currentX > screenWidth + 100.0f);

		if (outLeft || outRight)
		{
			setFlipX(!isFlipped);
			setY(static_cast<float>(RandInt(30, getScreen()->getHeight() - 80)));
		}
	}
	// virtual void Update(const double& dt)  override
	// {
	// 	Parent::Update(dt);
	// 	myFish* f = this;
	// 	if (f->getFlipX())
	// 	{
	// 		f->setX(f->getX() - f->getSpeed()*dt);
	// 		if (f->getX() < -100.f) {
	// 			f->setFlipX (!f->getFlipX());
	// 			f->setY((float)RandInt(30,getScreen()->getHeight()-80 ));
	// 	   }
	// 	} else {
	// 		f->setX(f->getX() + f->getSpeed()*dt);
	// 		if (f->getX() > (float)getScreen()->getWidth() + 100.f)
	// 		{
	// 			f->setFlipX(!f->getFlipX());
	// 			f->setY((float)RandInt(30,getScreen()->getHeight()-80 ));
	// 		}
	// 	}
 //
	// } //update)
	virtual void Draw() override
	{
		Parent::Draw();
		// mLabel->setPos(getX(), getY());
		// mLabel->Draw();
	}
	~myFish() {
		// SAFE_DELETE(mLabel);
	}
};
#endif //_MYFISH_H_
