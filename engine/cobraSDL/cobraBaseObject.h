//-----------------------------------------------------------------------------
// Cobra Game Game Engine
// Copyright (C) huehn-Software
//
// Author: T.Huehn (XXTH)
// Desc  : Base class for inheritance
//-----------------------------------------------------------------------------

#ifndef _COBRABASE_H_
#define _COBRABASE_H_

#include "cobraglobals.h"

/*
#ifdef COBRA_SDL3
	#include <SDL3/SDL.h>
	//#include <SDL3/SDL_opengl.h>
	#include <SDL3/SDL_opengles2.h>
#else
	#include <SDL2/SDL.h>
	#include <SDL2/SDL_opengl.h>
#endif
*/

class CobraBaseObject
{
private:
	bool mVisible;
public:
	CobraBaseObject() { mVisible=true;};
	virtual ~CobraBaseObject() {};
	virtual void Execute() {};
	virtual bool Initialize() { return true;};
	virtual void Deinitialize() {};
	virtual void Update(Uint32 dt) {}
	virtual void Draw() {};

	void  setVisible(bool value) {mVisible = value;}
	bool  getVisible() {return mVisible; }

};

#endif
