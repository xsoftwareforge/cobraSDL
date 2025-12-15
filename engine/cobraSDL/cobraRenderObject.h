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
// Cobra Game Engine
//
// Author: T.Huehn (XXTH)
// Desc  : Basic render object
//-----------------------------------------------------------------------------
#ifndef _COBRARENDEROBJECT_H_
#define _COBRARENDEROBJECT_H_

#ifdef COBRA_SDL3
	#include <SDL3/SDL.h>
#else
	#include <SDL2/SDL.h>
#endif
#include "cobraBaseObject.h"
#include "cobraTexture.h"
#include "cobraScreen.h"

class cobraRenderObject : public CobraBaseObject {

private:
	float mX,mY,mLayer, mRotation;
	int mWidth, mHeight;
	CobraTexture* mTexture;
	CobraScreen* mScreen;
	float mSpeed, mDirX, mDirY;
	bool mFlipX, mFlipY;
	int mFrame; //Textureframe
	int mFramesStart, mFramesEnd;
	int mAnimationDelay;
	int mAnimationTime; 


public:
	cobraRenderObject(CobraTexture* lTexture, CobraScreen* lScreen, int framesStart = 0, int framesEnd = 0)
	{
		CobraBaseObject();
		mTexture = lTexture;
		mScreen  = lScreen;
		mFlipX = false;
		mFlipY = false;
		mX = 0.f;
		mY = 0.f;
		mLayer = 0.f;
		mRotation = 0.f;
		mSpeed = 0;
		mWidth = 0;
		mHeight = 0;
		mDirX = 0.f;
		mDirY = 0.f;

		mFrame   = 0;
		mFramesStart = framesStart;
		mFramesEnd   = framesEnd;
		mAnimationDelay = 500; //ms
		mAnimationTime = 0;

	}
	virtual ~cobraRenderObject() {};
	CobraScreen* getScreen() { return mScreen; }
	CobraTexture* getTexture() { return mTexture; }
	float getX() {return mX; }
	float getY() {return mY; }
	int	  getWidth() { return mWidth; }
	int	  getHeight() { return mHeight; }
	float getRotation() {return mRotation; }
	float getLayer() {return mLayer; }
	float getSpeed() { return mSpeed; }
	float getDirX() {return mDirX; }
	float getDirY() {return mDirY; }
	bool  getFlipX() { return mFlipX; }
	bool  getFlipY() { return mFlipY; }
	int   getFramesStart()  { return mFramesStart; }
	int   getFramesEnd()  { return mFramesEnd; }
	int   getAnimationDelay()  { return mAnimationDelay; }

 
	void setX(const float& x) { this->mX = x; }
	void setY(const float& y) { this->mY = y; }
	void setWidth(const int& w) { mWidth = w; }
	void setHeight(const int& h) { mHeight = h; }
	void setPos(const float& x, const float& y) { mX = x; mY = y; }
	void setRotation(const float& rotation) { this->mRotation = rotation; }
	void setLayer(const float& layer) { this->mLayer = layer; }
	void setSpeed(const float& speed) { this->mSpeed = speed; }
	void setDirX(const float& dirX) { this->mDirX = dirX; }
	void setDirY(const float& dirY) { this->mDirY = dirY; }
	void setFlipX(bool flipX) { this->mFlipX = flipX; }
	void setFlipY(bool flipY) { this->mFlipY = flipY; }
	void setFramesStart(const int& framesStart)  { mFramesStart = framesStart; }
	void setFramesEnd( const int& framesEnd)  { mFramesEnd = framesEnd; }
	void setAnimationDelay( int animationDelay)  { mAnimationDelay = animationDelay; }
	void setTexture( CobraTexture* texture)  { mTexture = texture; }

	bool pointCollide(const float& lX, const float& lY);

	virtual void Update(const Uint32& dt) override;
	virtual void Draw() override;

};//class renderObject
#endif // #ifndef _COBRARENDEROBJECT_H_
