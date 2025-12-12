//-----------------------------------------------------------------------------
// Cobra Game Game Engine
// Copyright (C) 2012 ohmtal game studio
//
// Author: T.Huehn (XXTH)
// Desc  : Basic render object
//-----------------------------------------------------------------------------
#ifndef _COBRARENDEROBJECT_H_
#define _COBRARENDEROBJECT_H_

#ifdef COBRA_SDL3
	#include <SDL3/SDL.h>
	#include <SDL3/SDL_opengles2.h>
#else
	#include <SDL2/SDL.h>
	#include <SDL2/SDL_opengl.h>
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

 
	void setX(float x) { this->mX = x; }
	void setY(float y) { this->mY = y; }
	void setWidth(int w) { mWidth = w; }
	void setHeight(int h) { mHeight = h; }
	void setPos(float x, float y) { mX = x; mY = y; }
	void setRotation(float rotation) { this->mRotation = rotation; }
	void setLayer(float layer) { this->mLayer = layer; }
	void setSpeed(float speed) { this->mSpeed = speed; }
	void setDirX(float dirX) { this->mDirX = dirX; }
	void setDirY(float dirY) { this->mDirY = dirY; }
	void setFlipX(bool flipX) { this->mFlipX = flipX; }
	void setFlipY(bool flipY) { this->mFlipY = flipY; }
	void setFramesStart(int framesStart)  { mFramesStart = framesStart; }
	void setFramesEnd( int framesEnd)  { mFramesEnd = framesEnd; }
	void setAnimationDelay( int animationDelay)  { mAnimationDelay = animationDelay; }
	void setTexture( CobraTexture* texture)  { mTexture = texture; }

	bool pointCollide(float lX, float lY);

	virtual void Update(Uint32 dt) override;
	virtual void Draw() override;

};//class renderObject
#endif // #ifndef _COBRARENDEROBJECT_H_
