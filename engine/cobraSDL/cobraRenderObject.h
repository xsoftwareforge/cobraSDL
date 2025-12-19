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
#pragma once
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
#include "cobraRender2D.h"

class cobraRenderObject : public CobraBaseObject {

private:
	// F32 mX,mY,mLayer, mRotation;
	// S32 mWidth, mHeight;
	// CobraTexture* mTexture;
	// bool mFlipX, mFlipY;
	// S32 mFrame; //Textureframe
	// bool mIsGuiElement;
	DrawParams2D mDrawParams;

	CobraScreen* mScreen;
	F32 mSpeed, mDirX, mDirY;
	S32 mFramesStart, mFramesEnd;
	S32 mAnimationDelay;
	S32 mAnimationTime;


public:
	// cobraRenderObject(CobraTexture* lTexture, CobraScreen* lScreen, S32 framesStart = 0, S32 framesEnd = 0)
	// {
	// 	CobraBaseObject();
	// 	mDrawParams.image = lTexture; // mTexture = lTexture;
	// 	mScreen  = lScreen;
	// 	mDrawParams.flipX = false; // mFlipX = false;
	// 	mDrawParams.flipY = false; // mFlipY = false;
	// 	mDrawParams.x = 0.f; //   mX = 0.f;
	// 	mDrawParams.y = 0.f; // mY = 0.f;
	// 	mDrawParams.z = 0.f; //  mLayer = 0.f;
	// 	mDrawParams.rot = 0.f; // mRotation = 0.f;
 //
 //
	// 	mSpeed = 0;
	// 	mDrawParams.w = 0; // mWidth = 0;
	// 	mDrawParams.h = 0; // mHeight = 0;
	// 	mDirX = 0.f;
	// 	mDirY = 0.f;
 //
	// 	mDrawParams.imgId = 0; // mFrame   = 0;
	// 	mFramesStart = framesStart;
	// 	mFramesEnd   = framesEnd;
	// 	mAnimationDelay = 500; //ms
	// 	mAnimationTime = 0;
	// 	mDrawParams.isGuiElement  = false;
 //
	// }
	cobraRenderObject(CobraTexture* lTexture, CobraScreen* lScreen, S32 framesStart = 0, S32 framesEnd = 0)
	: mScreen(lScreen)
	, mSpeed(0.0f)
	, mDirX(0.0f)
	, mDirY(0.0f)
	, mFramesStart(framesStart)
	, mFramesEnd(framesEnd)
	, mAnimationDelay(500)
	, mAnimationTime(0)
	{
		// Set DrawParams defaults
		mDrawParams.image = lTexture;
		mDrawParams.x = 0.f;
		mDrawParams.y = 0.f;
		mDrawParams.z = 0.f;
		mDrawParams.w = 0;
		mDrawParams.h = 0;
		mDrawParams.rot = 0.f;
		mDrawParams.flipX = false;
		mDrawParams.flipY = false;
		mDrawParams.imgId = 0;
		mDrawParams.isGuiElement = false;
	}

	virtual ~cobraRenderObject() {};
	CobraScreen* getScreen() { return mScreen; }
	CobraTexture* getTexture() { return mDrawParams.image; }

	DrawParams2D& getDrawParams() { return mDrawParams; }
	const DrawParams2D& getDrawParams() const { return mDrawParams; }

	F32 getX() const {return mDrawParams.x; }
	F32 getY() const {return mDrawParams.y; }
	S32 getWidth() const { return mDrawParams.w; }
	S32 getHeight() const { return mDrawParams.h; }
	RectI getRectI() const { return mDrawParams.getRectI(); }
	F32 getRotation() const {return mDrawParams.rot; }
	F32 getLayer() const {return mDrawParams.getLayer(); }
	F32 getSpeed() const { return mSpeed; }
	F32 getDirX() const {return mDirX; }
	F32 getDirY() const {return mDirY; }
	bool  getFlipX() const { return mDrawParams.flipX; }
	bool  getFlipY() const { return mDrawParams.flipY; }
	S32   getFramesStart() const { return mFramesStart; }
	S32   getFramesEnd() const { return mFramesEnd; }
	S32   getAnimationDelay() const { return mAnimationDelay; }
 
	void setX(const F32& x) { mDrawParams.x = x; }
	void setY(const F32& y) { mDrawParams.y = y; }
	void setWidth(const S32& w) { mDrawParams.w = w; }
	void setHeight(const S32& h) { mDrawParams.h = h; }
	void setPos(const F32& x, const F32& y) { mDrawParams.x = x; mDrawParams.y = y; }
	void setRotation(const F32& rotation) { mDrawParams.rot = rotation; }
	void setLayer(const F32& layer) { mDrawParams.z = layer; }
	void setSpeed(const F32& speed) { this->mSpeed = speed; }
	void setDirX(const F32& dirX) { this->mDirX = dirX; }
	void setDirY(const F32& dirY) { this->mDirY = dirY; }
	void setFlipX(const bool& flipX) { mDrawParams.flipX = flipX; }
	void setFlipY(const bool& flipY) { mDrawParams.flipY = flipY; }
	void setFramesStart(const S32& framesStart)  { mFramesStart = framesStart; }
	void setFramesEnd( const S32& framesEnd)  { mFramesEnd = framesEnd; }
	void setAnimationDelay(const S32& animationDelay)  { mAnimationDelay = animationDelay; }
	void setTexture( CobraTexture* texture)  { mDrawParams.image = texture; }

	void setIsGuiElement( bool value ) { mDrawParams.isGuiElement = value; }
	bool getIsGuiElement() { return mDrawParams.isGuiElement; }

	bool pointCollide(const F32& lX, const F32& lY);

	virtual void Update(const double& dt) override;
	virtual void Draw() override;

};//class renderObject
#endif // #ifndef _COBRARENDEROBJECT_H_
