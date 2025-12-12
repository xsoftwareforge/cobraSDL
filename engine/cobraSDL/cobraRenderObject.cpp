#include "cobraRenderObject.h"

#ifdef COBRA_SDL3
	#include <SDL3/SDL.h>
	#include <SDL3/SDL_opengles2.h>
#else
	#include <SDL2/SDL.h>
	#include <SDL2/SDL_opengl.h>
#endif
//--------------------------------------------------------------------------------------
void cobraRenderObject::Update(Uint32 dt)
{

	if (mFramesEnd - mFramesStart > 0){
		mAnimationTime += dt; 
		if ( mAnimationTime  > mAnimationDelay){
			if (mFrame + 1 > mFramesEnd)
				mFrame = mFramesStart;
			else
				mFrame++;
			mAnimationTime = 0;
		}
	}
}
//--------------------------------------------------------------------------------------
void cobraRenderObject::Draw()
{
	if (!getVisible())
		return;
	mScreen->draw2DStretch(mTexture , mFrame, mX,mY,mLayer,mWidth, mHeight,mRotation,mFlipX,mFlipY); 
}

bool cobraRenderObject::pointCollide(float lX, float lY)
{
	float halfWidth = (float)getWidth() / 2.f;
	float halfHeight = (float) getHeight() / 2.f;
 	if (lX >= getX() - halfWidth && lX <= getX()+halfWidth
		&& lY >= getY() - halfHeight && lY <= getY() + halfHeight)
		return true;
	return false;
}
