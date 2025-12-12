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
		setLayer((float)RandInRange(0.f, 0.11f));
		if (RandInt(0,1) == 0)
			setFlipX(false);
		else
			setFlipX(true);

		setSpeed ((float)RandInRange(0.01f, 0.06f));

		Log("Fish (%d) x:%f, y:%f speed:%f\n",mFishType,  getX(),getY(),getSpeed());

		setAnimationDelay(250);

		// mLabel = new cobraBitmapFont(lFontTex, lScreen);
		// mLabel->setCharSize(13,28);
		// mLabel->setColor(1.f,1.f,1.f,1.f);
		// mLabel->setCaption("%d", mFishType);


	}

	virtual void Update(Uint32 dt) override
	{
		Parent::Update(dt);
		myFish* f = this;
		if (f->getFlipX())
		{
			f->setX(f->getX() - f->getSpeed()*dt);
			if (f->getX() < -100.f) {
				f->setFlipX (!f->getFlipX());
				f->setY((float)RandInt(30,getScreen()->getHeight()-80 ));
		   }
		} else {
			f->setX(f->getX() + f->getSpeed()*dt);
			if (f->getX() > (float)getScreen()->getWidth() + 100.f)
			{
				f->setFlipX(!f->getFlipX());
				f->setY((float)RandInt(30,getScreen()->getHeight()-80 ));
			}
		}

	} //update)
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
