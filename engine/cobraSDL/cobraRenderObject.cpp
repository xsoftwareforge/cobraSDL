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
