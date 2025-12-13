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

#include "cobraglobals.h"
#ifdef COBRA_SDL3
	#include <SDL3/SDL.h>
	#include <SDL3/SDL_opengl.h>
#else
	#include <SDL2/SDL.h>
	#include <SDL2/SDL_opengl.h>
#endif

#include <GL/glu.h>

#include "cobraScreen.h"
#include "errorlog.h"


	//-------------------------------------------------------------------------------
    // Howto:
    //  1.) create Object with Videomode, default is OPENGL2D
    //  2.) check getVideoFailed(), it true you may terminate the application!
	//  3.) call prepare Video to see if the machine can handle your settings
	//	4.) call setCaption and optional setIcon
	//  5.) call init
    //  6.) since Version 0.241126 pseudo FullScreen is used.
	//-------------------------------------------------------------------------------
	//Con/Destructor
	CobraScreen::CobraScreen(VideoMode lVM) 
	{
#ifdef COBRA_SDL3
		if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
#else
		if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0) {
#endif
			mSDLVideoFailed = true;
			return;
		}
		mSDLVideoFailed = false;
		// mScreen		 = NULL;
		// mVideo		 = NULL;
		mWindow		 = NULL;
	    mScreenMode  = lVM;
		setWidth(1152);
		setHeight(648);
	    mColor_depth = 32;
	    mFullScreen	 = false;
		mVsync		 = true;  // XXTH not used anymore - use minDT!
		mScaleScreen = true; // Scale the screen when resized
	    mFsaa		 = 0;    // XXTH not used anymore

	    mCaption 	 = "cobraSDL";
		mScaleX 	 = 1.f;
		mScaleY		 = 1.f;


 	    mScreenFlags = SDL_WINDOW_OPENGL;
		mScreenFlags |= SDL_WINDOW_RESIZABLE ;



		//FIXME  static int lGL_Context = SDL_GL_CONTEXT_PROFILE_ES;
		static int lGL_Context = SDL_GL_CONTEXT_PROFILE_CORE;
		// static int lGL_Context = SDL_GL_CONTEXT_PROFILE_COMPATIBILITY;

		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, lGL_Context);
		SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
		SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

	}

	CobraScreen::~CobraScreen()
	{
		if (mGL_Context) {
#ifdef COBRA_SDL3
			SDL_GL_DestroyContext(mGL_Context);
#else
			SDL_GL_DeleteContext(mGL_Context);
#endif
			mGL_Context = NULL;
		}
		if (mWindow) {
			SDL_DestroyWindow(mWindow);
			mWindow = NULL;
		}
	}
	//-------------------------------------------------------------------------------

	bool CobraScreen::toggleFullScreen()
	{
		Uint32 windowFlags = SDL_GetWindowFlags(mWindow);
		bool isFullscreen =
#ifdef COBRA_SDL3
			(windowFlags & SDL_WINDOW_FULLSCREEN) != 0;
#else
			(windowFlags & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_FULLSCREEN_DESKTOP)) != 0;
#endif
		bool targetFullscreen = !isFullscreen;

#ifdef COBRA_SDL3
		bool lResultBool = SDL_SetWindowFullscreen(mWindow, targetFullscreen);
#else //SDL2
		Uint32 mode = targetFullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0;
		bool lResultBool = (SDL_SetWindowFullscreen(mWindow, mode) == 0);
#endif

		if (!lResultBool)
		{
			Log("Failed to toggle FullScreen !");
			return false;
		}

		mFullScreen = targetFullscreen;

		return true;
	}
	//-------------------------------------------------------------------------------
	bool CobraScreen::prepareMode(Uint32 lWidth, Uint32 lHeight, bool lFullScreen, bool lVsync, Uint32 lFsaa)
	{

		setWidth(lWidth);
		setHeight(lHeight);
	    mColor_depth = 32;
		mFullScreen	 = lFullScreen;
		mVsync		 = lVsync;
		mFsaa		 = lFsaa;

		SDL_SetWindowSize(mWindow,lWidth,lHeight);

		return true;
	}
	//-------------------------------------------------------------------------------
	bool CobraScreen::init()
	{


	Uint32 sdlflags = mScreenFlags;
	if (mFullScreen) {
#ifdef COBRA_SDL3
		sdlflags |= SDL_WINDOW_FULLSCREEN;
#else
		sdlflags |= SDL_WINDOW_FULLSCREEN_DESKTOP;
#endif
	}


#ifdef COBRA_SDL3
 		 mWindow = SDL_CreateWindow(mCaption,  getWidth(), getHeight(), sdlflags );
#else
		 mWindow = SDL_CreateWindow(mCaption, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, getWidth(), getHeight(), sdlflags );
#endif


		 if (!mWindow)
		 {
			 Log("CRITICAL: Failed to create the SDL Window: %s", SDL_GetError());
			 return false;
		}

		//2025-10-29
		SDL_SetWindowMinimumSize(mWindow, 320, 240);


		  mGL_Context = SDL_GL_CreateContext(mWindow);

		 if (!mGL_Context) {
			 Log("CRITICAL:  Failed to create the OpenGL Context: %s", SDL_GetError());
			 return false;
		}


		//************ DEFAULT VM_OPENGL2D ********
		if (mScreenMode == VM_OPENGL2D) {
			// Enable blending
			glEnable(GL_BLEND);

			// "Normal" blending
			glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

			// Enable line/point smoothing.
			glEnable(GL_LINE_SMOOTH);
			glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
			glEnable(GL_POINT_SMOOTH);
			glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);


			// Enable textures
			glEnable(GL_TEXTURE_2D);	

			// Set the viewport to top-left corner
			glViewport(0,0, getWidth(), getHeight());

			// Reset the projection matrix
			glMatrixMode(GL_PROJECTION);
			glLoadIdentity();

			// Set up orthographic view (no depth)
			glOrtho(0.0, getWidth(), getHeight(),0.0, -1.0, 1.0);

			// Reset modelview matrix
			glMatrixMode(GL_MODELVIEW);
			glLoadIdentity();

		} else if (mScreenMode == VM_OPENGL) {

			glShadeModel(GL_SMOOTH);							// Enable Smooth Shading
			glClearColor(0.0f,0.0f,0.0f,0.0f);					// Black Background
			glClearDepth(1.0f);									// Depth Buffer Setup
			glDisable(GL_DEPTH_TEST);							// Disable Depth Testing
			glEnable(GL_BLEND);									// Enable Blending
			glBlendFunc(GL_SRC_ALPHA,GL_ONE);					// Type Of Blending To Perform
			glHint(GL_PERSPECTIVE_CORRECTION_HINT,GL_NICEST);	// Really Nice Perspective Calculations
			glHint(GL_POINT_SMOOTH_HINT,GL_NICEST);				// Really Nice Point Smoothing
			glViewport(0,0,getWidth(), getHeight());						// Reset The Current Viewport

			glMatrixMode(GL_PROJECTION);						// Select The Projection Matrix
			glLoadIdentity();									// Reset The Projection Matrix

			// Calculate The Aspect Ratio Of The Window
			gluPerspective(45.0f,(GLfloat)getWidth()/(GLfloat)getHeight(),0.1f,200.0f);

			glMatrixMode(GL_MODELVIEW);							// Select The Modelview Matrix
			glLoadIdentity();									// Reset The Modelview Matrix

		}


		// mhh dont have SDL_Renderer SDL_SetRenderVSync()
		 if (!mVsync)
			SDL_GL_SetSwapInterval(0);

		return true;
	}
	//-------------------------------------------------------------------------------
	bool CobraScreen::updateWindowSize(Uint32 lWidth, Uint32 lHeight)
	{

		//************ DEFAULT VM_OPENGL2D ********
		if (mScreenMode == VM_OPENGL2D) {
			// Set the viewport to top-left corner
			if (mScaleScreen) {
				glViewport(0,0, lWidth, lHeight);
			} else {
				glViewport(0,0, getWidth(), getHeight());
			}

			// Reset the projection matrix
			glMatrixMode(GL_PROJECTION);
			glLoadIdentity();

			//scaled screen since 2024-11-16
			if (mScaleScreen) {
				glOrtho(0.0, getWidth(), getHeight(),0.0, -1.0, 1.0);

			} else {
				// Set up orthographic view (no depth)
				glOrtho(0.0, getWidth(), getHeight(),0.0, -1.0, 1.0);
			}

			mScaleX = (float)lWidth / (float)getWidth();
			mScaleY = (float)lHeight / (float)getHeight();


			Log("updateWindowSize baseSize:(%d, %d) windowSize:(%d, %d) scale allowed: %d scaleX:%5.3f, scaleY=%5.3f",
					getWidth(), getHeight(), lWidth, lHeight
					, mScaleScreen, mScaleX, mScaleY);

			// Reset modelview matrix
			glMatrixMode(GL_MODELVIEW);
			glLoadIdentity();



		} else if (mScreenMode == VM_OPENGL) {

			glViewport(0,0,getWidth(), getHeight());						// Reset The Current Viewport

			glMatrixMode(GL_PROJECTION);						// Select The Projection Matrix
			glLoadIdentity();									// Reset The Projection Matrix

			// Calculate The Aspect Ratio Of The Window
			gluPerspective(45.0f,(GLfloat)getWidth()/(GLfloat)getHeight(),0.1f,200.0f);

			glMatrixMode(GL_MODELVIEW);							// Select The Modelview Matrix
			glLoadIdentity();									// Reset The Modelview Matrix

		}
		return true;

	}
	//-------------------------------------------------------------------------------
	bool CobraScreen::setCaption(const char* lCaption)
	{
		if (!mWindow)
			return false;
		mCaption = lCaption;


	#ifdef COBRA_SDL3
		if (mWindow && !SDL_SetWindowTitle(mWindow, mCaption)) {
			Log("Failed to set Window Title!!!");
			return false;
		}
	#else
		SDL_SetWindowTitle(mWindow, mCaption);
	#endif
		return true;
	}
	//-------------------------------------------------------------------------------
	bool CobraScreen::setIcon(const char* lFilename)
	{
		if (!mWindow){
			Log("Cant set Icon, init Window first!");
			return false;
		}


		SDL_Surface *Icon;

		if( (Icon = SDL_LoadBMP(lFilename)) == NULL)
		{
			Log("Unable to load icon: %s\n", SDL_GetError() );
			return false;
		}

		if( (Icon->w%8) != 0)
		{
			Log("Icon width must be a multiple of 8\n" );
			//SDL2 SDL_FreeSurface(Icon);
#ifdef COBRA_SDL3
			SDL_DestroySurface(Icon);
#else
			SDL_FreeSurface(Icon);
#endif

			return false;
		}

#ifdef COBRA_SDL3
		SDL_SetSurfaceColorKey(Icon, true, *((Uint8 *)Icon->pixels));
#else
		SDL_SetColorKey(Icon, SDL_TRUE, *((Uint8 *)Icon->pixels));
#endif

		SDL_SetWindowIcon(mWindow, Icon);

		return true;

	}

	//-------------------------------------------------------------------------------
	bool CobraScreen::setCursor(const char* lFilename,  int hot_x, int hot_y)
	{
		if (!mWindow){
			Log("Cant set cursor, init Window first!");
			return false;
		}

		SDL_Surface *myCursor;
		if( (myCursor = SDL_LoadBMP(lFilename)) == NULL)
		{
			Log("Unable to load cursor: %s\n", SDL_GetError() );
			return false;
		}

		SDL_Cursor *cursor = SDL_CreateColorCursor(myCursor, hot_x, hot_y);
		if (cursor == NULL)
		{
			Log("failed to create cursor: %s\n", SDL_GetError() );
			return false;
		}
#ifdef COBRA_SDL3
		return SDL_SetCursor(cursor);
#else
		SDL_SetCursor(cursor);
		return true;
#endif
	}
//-------------------------------------------------------------------------------
bool CobraScreen::draw2DStretch(CobraTexture* img, Uint32 imgId,float x, float y, float z, Uint32 w, Uint32 h, float rot
								, bool flipX, bool flipY, F32 lAlpha, bool doBlend, bool setWhiteColor) 
{



	if (!img || !img->getHandle()) {
		//Log("invalid image or image handle!\n");
		return false;
	}



	if (setWhiteColor)
		glColor4f( 1.0f, 1.0f, 1.0f, 1.0f );

	if (doBlend)
	{
		//add possible transparency only makes sense if alpha != 1.f
		glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	}


	glEnable(GL_TEXTURE_2D);
	glBindTexture( GL_TEXTURE_2D, img->getHandle() );

	if (lAlpha > 0.0f) {
		glEnable(GL_ALPHA_TEST);
		glAlphaFunc(GL_GREATER, lAlpha);
	}

	glPushMatrix();
	glTranslatef(x, y, -z);

	if (rot != 0.f) 
		glRotatef(rot, 0,0,1);

	// flip image
	if (!flipX && !flipY) {
	   glScalef(1.0f, 1.0f, 1.0f);
	} else {
		if (flipX ) {
           glScalef(-1.0f, 1.0f, 1.0f);
		} 
		if (flipY ) {
         glScalef(1.0f, -1.0f, 1.0f);
		}
	}

    float cx = (float)w / 2;
	float cy = (float)h / 2;

	//center the image
	glTranslatef(-cx, -cy, 0);

    int aCols = img->getCols();
	int aRows = img->getRows();

    int maxCells =  aCols * aRows;
	imgId =  imgId % maxCells ; //failsave imgid

	float texW = 1 / (float) aCols;
	float texH = 1 / (float) aRows;

    int aColIdx = imgId % aCols;
	int aRowIdx = imgId / aCols; 

 	float texLeft   = (float)aColIdx * texW;
    float texRight  = texLeft + texW;
    float texTop    = (float)aRowIdx * texH;
    float texBottom = texTop  + texH;

/* zu blöd heute

	//glVertex4f( GLfloat(x), GLfloat(y), 0.0f, 1.0f );
	float vertices[] =
	{
		GLfloat(w), 0.f, 0.0, // top right corner
		0.f, 0.f, 0.0, // top left corner
		0.f, GLfloat(h), 0.0, // bottom left corner
		GLfloat(w), GLfloat(h), 0.0 // bottom right corner
	};

	float texCoords[] =
	{
		texLeft + w, texTop, 0.0, // top right corner
		texLeft, texTop, 0.0, // top left corner
		texLeft, texTop + h, 0.0, // bottom left corner
		texLeft + w, texTop + h, 0.0 // bottom right corner
	};


	glEnableClientState( GL_VERTEX_ARRAY );
	glVertexPointer( 3, GL_FLOAT, 0, vertices ); // point to the vertices to be used
	//glDrawArrays( GL_LINES, 0, sizeof(vertices) );
	glDrawArrays( GL_QUADS, 0, 4 ); // draw the vertixes

	glDisableClientState( GL_VERTEX_ARRAY );

*/
	/*

	glEnableClientState( GL_TEXTURE_COORD_ARRAY );
	glTexCoordPointer( 2, GL_FLOAT, 2*sizeof(GL_FLOAT), texCoords );

	glEnableClientState( GL_VERTEX_ARRAY ); // tell OpenGL that you're using a vertex array for fixed-function attribute
	glVertexPointer( 3, GL_FLOAT, 0, vertices ); // point to the vertices to be used
	glDrawArrays( GL_QUADS, 0, 4 ); // draw the vertixes
	glDisableClientState( GL_VERTEX_ARRAY ); // tell OpenGL that you're finished using the vertex arrayattribute

	*/

/* Old OPENGL Stuff: */
	glBegin(GL_QUADS);
		glTexCoord2f(texLeft,texTop);		glVertex2i(0,0);
		glTexCoord2f(texLeft, texBottom);	glVertex2i(0,h);
		glTexCoord2f(texRight, texBottom);	glVertex2i(w,h);
		glTexCoord2f(texRight, texTop);		glVertex2i(w,0);
	glEnd();


	if (doBlend)
		glDisable(GL_BLEND);

	glPopMatrix();

	return true;
}

