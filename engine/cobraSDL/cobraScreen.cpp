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
#include <GL/glew.h>
#ifdef COBRA_SDL3
	#include <SDL3/SDL.h>
	#include <SDL3/SDL_opengl.h>
#else
	#include <SDL2/SDL.h>
	#include <SDL2/SDL_opengl.h>
#endif

//XXTH_MODERN #include <GL/glu.h>

#include "cobraScreen.h"
#include "errorlog.h"
#include "misc.h"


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

		mDefaultShaderProgram = mVBO = mVAO = mEBO = 0;
		mModelLoc = mProjLoc = mTintLoc = mAlphaLoc = mFlipLoc = 0;
		mTimeLoc = 0;
		mTexOffsetLoc = mTexSizeLoc = 0;

		//static int lGL_Context = SDL_GL_CONTEXT_PROFILE_ES;
		static int lGL_Context = SDL_GL_CONTEXT_PROFILE_CORE;
		// static int lGL_Context = SDL_GL_CONTEXT_PROFILE_COMPATIBILITY;

		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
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

		if (!mShaderFailed)
		{
			// Cleanup
			glDeleteProgram(mDefaultShaderProgram);
			glDeleteVertexArrays(1, &mVAO);
			glDeleteBuffers(1, &mVBO);
			glDeleteBuffers(1, &mEBO);
		}

		// glDisable(GL_FRAMEBUFFER_SRGB);  //fix for washed out images ?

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

		//XXTH_MODERN
		glewExperimental = GL_TRUE;
		glewInit();

#ifdef COBRA_DEBUG
	// catch OpenGL Errors - Enable it after glewInit()
	#define GL_CHECK_ERROR() checkGLError(__FILE__, __LINE__)
	if (glDebugMessageCallback) {
		glEnable(GL_DEBUG_OUTPUT);
		glEnable(GL_DEBUG_OUTPUT_SYNCHRONOUS); // Ensures error is reported exactly when it happens
		glDebugMessageCallback(glDebugOutput, NULL);
		glDebugMessageControl(GL_DONT_CARE, GL_DONT_CARE, GL_DONT_CARE, 0, NULL, GL_TRUE);
		Log("Debug Mode: OpenGL Error Logging Enabled\n");
	}
#else
	#define GL_CHECK_ERROR()
	printf("Release Mode: Performance Optimized\n");
#endif


		//************ DEFAULT VM_OPENGL2D ********
		if (mScreenMode == VM_OPENGL2D) {

			glViewport(0, 0, getWidth(), getHeight());
			glEnable(GL_BLEND);
			glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

			// Smoothing (Optional)
			glEnable(GL_LINE_SMOOTH);
			glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);


			//XXTH_MODERN
			// // Enable blending
			// glEnable(GL_BLEND);
			// // "Normal" blending
			// glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
			// // Enable line/point smoothing.
			// glEnable(GL_LINE_SMOOTH);
			// glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
			// glEnable(GL_POINT_SMOOTH);
			// glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);
			// // Enable textures
			// glEnable(GL_TEXTURE_2D);
			// // Set the viewport to top-left corner
			// glViewport(0,0, getWidth(), getHeight());
			// // Reset the projection matrix
			// glMatrixMode(GL_PROJECTION);
			// glLoadIdentity();
			// // Set up orthographic view (no depth)
			// glOrtho(0.0, getWidth(), getHeight(),0.0, -1.0, 1.0);
			// // Reset modelview matrix
			// glMatrixMode(GL_MODELVIEW);
			// glLoadIdentity();

		} else if (mScreenMode == VM_OPENGL) {

			Log("Error ScreenMode VM_OPENGL (%d) not implemented ! ", mScreenMode);
			// XXTH_MODERN
			// glShadeModel(GL_SMOOTH);							// Enable Smooth Shading
			// glClearColor(0.0f,0.0f,0.0f,0.0f);					// Black Background
			// glClearDepth(1.0f);									// Depth Buffer Setup
			// glDisable(GL_DEPTH_TEST);							// Disable Depth Testing
			// glEnable(GL_BLEND);									// Enable Blending
			// glBlendFunc(GL_SRC_ALPHA,GL_ONE);					// Type Of Blending To Perform
			// glHint(GL_PERSPECTIVE_CORRECTION_HINT,GL_NICEST);	// Really Nice Perspective Calculations
			// glHint(GL_POINT_SMOOTH_HINT,GL_NICEST);				// Really Nice Point Smoothing
			// glViewport(0,0,getWidth(), getHeight());						// Reset The Current Viewport
			// glMatrixMode(GL_PROJECTION);						// Select The Projection Matrix
			// glLoadIdentity();									// Reset The Projection Matrix
			// // Calculate The Aspect Ratio Of The Window
			// gluPerspective(45.0f,(GLfloat)getWidth()/(GLfloat)getHeight(),0.1f,200.0f);
			// glMatrixMode(GL_MODELVIEW);							// Select The Modelview Matrix
			// glLoadIdentity();									// Reset The Modelview Matrix

		} else {
			Log("Error ScreenMode %d not implemented ! ", mScreenMode);
		}


		// mhh dont have SDL_Renderer SDL_SetRenderVSync()
		 if (!mVsync)
			SDL_GL_SetSwapInterval(0);

		if (!loadDefaultShader())
		{
			mShaderFailed = true; // handled with getVideoFailed
			return false;
		} else {
			mShaderFailed = false;
		}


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

			mScaleX = (float)lWidth / (float)getWidth();
			mScaleY = (float)lHeight / (float)getHeight();

			createOrthoMatrix(0.0f, getWidth(), getHeight(), 0.0f, -100.0f, 100.0f, mOrtho);

			//XXTH_MODERN
			// // Reset the projection matrix
			// glMatrixMode(GL_PROJECTION);
			// glLoadIdentity();
   //
			// //scaled screen since 2024-11-16
			// if (mScaleScreen) {
			// 	glOrtho(0.0, getWidth(), getHeight(),0.0, -1.0, 1.0);
   //
			// } else {
			// 	// Set up orthographic view (no depth)
			// 	glOrtho(0.0, getWidth(), getHeight(),0.0, -1.0, 1.0);
			// }
   //
   //
   //
			// Log("updateWindowSize baseSize:(%d, %d) windowSize:(%d, %d) scale allowed: %d scaleX:%5.3f, scaleY=%5.3f\n",
			// 		getWidth(), getHeight(), lWidth, lHeight
			// 		, mScaleScreen, mScaleX, mScaleY);
   //
			// // Reset modelview matrix
			// glMatrixMode(GL_MODELVIEW);
			// glLoadIdentity();



		} else if (mScreenMode == VM_OPENGL) {

			// glViewport(0,0,getWidth(), getHeight());						// Reset The Current Viewport
   //
			// glMatrixMode(GL_PROJECTION);						// Select The Projection Matrix
			// glLoadIdentity();									// Reset The Projection Matrix
   //
			// // Calculate The Aspect Ratio Of The Window
			// gluPerspective(45.0f,(GLfloat)getWidth()/(GLfloat)getHeight(),0.1f,200.0f);
   //
			// glMatrixMode(GL_MODELVIEW);							// Select The Modelview Matrix
			// glLoadIdentity();									// Reset The Modelview Matrix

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
//-------------------------------------------------------------------------------
//FIXME move this to another source file and make it more flexible .. like
//		loading  shaders
//
const char* vertexShaderSource = "#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n"
"layout (location = 1) in vec2 aTexCoord;\n"
"out vec2 TexCoord;\n"
"uniform mat4 model = mat4(1.0);\n"      // Die Transformation des Objekts
"uniform mat4 projection = mat4(1.0);\n" // Die Matrix
"void main() {\n"
"   gl_Position = projection * model * vec4(aPos, 1.0);\n"
"   TexCoord = aTexCoord;\n"
"}\0";



const char* fragmentShaderSource = "#version 330 core\n"
"out vec4 FragColor;\n"
"in vec2 TexCoord;\n"
"uniform sampler2D ourTexture;\n"
"uniform vec4 uTint = vec4(1.0, 1.0, 1.0, 1.0);\n"
"uniform float uAlphaThreshold = 0.0;\n"
"uniform vec2 uTexOffset;\n"
"uniform vec2 uTexSize;\n"
"uniform vec2 uFlip;\n"
"uniform float uTime = 0.0;\n"
"void main() {\n"
"	 vec2 finalUV = uTexOffset + (TexCoord * uTexSize);\n"
"    \n"

// --- ADDED: Apply the scrolling offset ---
// We only modify the X (U) coordinate here for horizontal scroll
"    finalUV.x += uTime;\n"

// --- Apply the UV Flip ---
// If uFlip.x is -1, flip the X around the 0.5 center point: 1.0 - finalUV.x
// If uFlip.x is 1, keep finalUV.x the same.
"    if (uFlip.x < 0.0) finalUV.x = 1.0 - finalUV.x;\n"
"    if (uFlip.y < 0.0) finalUV.y = 1.0 - finalUV.y;\n"

"    vec4 texColor = texture(ourTexture, finalUV);\n"
"    \n"

// --- Add Gamma Correction Step Here ---
// Approximate conversion from sRGB (file) to Linear RGB (math space)
"    texColor.rgb = pow(texColor.rgb, vec3(2.2)); \n"

"    if (texColor.a <= uAlphaThreshold) {\n"
"        discard;\n"
"    }\n"
"   FragColor = texColor * uTint; \n"
"}\n";
//-------------------------------------------------------------------------------
bool CobraScreen::loadDefaultShader()
{

	// 2. Shader compile
	GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
	glCompileShader(vertexShader);

	GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
	glCompileShader(fragmentShader);

	mDefaultShaderProgram = glCreateProgram();
	glAttachShader(mDefaultShaderProgram, vertexShader);
	glAttachShader(mDefaultShaderProgram, fragmentShader);
	glLinkProgram(mDefaultShaderProgram);
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);

	GLint success;
	GLchar infoLog[512];

	// Status abfragen
	glGetProgramiv(mDefaultShaderProgram, GL_LINK_STATUS, &success);

	if (!success) {
		glGetShaderInfoLog(mDefaultShaderProgram, 512, NULL, infoLog);
		Log("ERROR::SHADER::COMPILATION_FAILED\n%s\n", infoLog);
		//cleanup
		glDeleteProgram(mDefaultShaderProgram);
		mDefaultShaderProgram = 0;
		// bye bye
		return false;
	}


	// shader variables
	mModelLoc = glGetUniformLocation(mDefaultShaderProgram, "model");
	mProjLoc = glGetUniformLocation(mDefaultShaderProgram, "projection");
	mTintLoc = glGetUniformLocation(mDefaultShaderProgram, "uTint");
	mAlphaLoc = glGetUniformLocation(mDefaultShaderProgram, "uAlphaThreshold");
	mTexOffsetLoc = glGetUniformLocation(mDefaultShaderProgram, "uTexOffset");
	mTexSizeLoc = glGetUniformLocation(mDefaultShaderProgram, "uTexSize");
	mFlipLoc = glGetUniformLocation(mDefaultShaderProgram, "uFlip");
	mTimeLoc = glGetUniformLocation(mDefaultShaderProgram, "uTime");




	// FIXME that should not added here ... hackfest
	float vertices[] = {
		0.5f,  0.5f, 0.0f,  1.0f, 1.0f, // Top Right
		0.5f, -0.5f, 0.0f,  1.0f, 0.0f, // Bottom Right
		-0.5f, -0.5f, 0.0f,  0.0f, 0.0f, // Bottom Left
		-0.5f,  0.5f, 0.0f,  0.0f, 1.0f  // Top Left
	};


	unsigned int indices[] = {
		0, 1, 3, // Erstes Dreieck
		1, 2, 3  // Zweites Dreieck
	};



	// GLuint VBO, VAO, EBO;
	glGenVertexArrays(1, &mVAO);
	glGenBuffers(1, &mVBO);
	glGenBuffers(1, &mEBO);

	glBindVertexArray(mVAO);

	glBindBuffer(GL_ARRAY_BUFFER, mVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mEBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	// Attribut 0: Position
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	// Attribut 1: Textur
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);


	// Set the projection once (or when window resizes)

	createOrthoMatrix(0.0f, getWidth(), getHeight(), 0.0f, -100.0f, 100.0f, mOrtho);

	return true;
}
//-------------------------------------------------------------------------------
bool CobraScreen::uglyDraw2DStretch(CobraTexture* limg, Uint32 limgId,float lx, float ly, float lz, Uint32 lw, Uint32 lh, float lrot,
									bool lflipX, bool lflipY, F32 lAlpha, bool ldoBlend, Color4f lColor  )
{
	DrawParams2D dp; // Creates the object
	dp.image = limg;
	dp.imgId = limgId;
	dp.x = lx;
	dp.y = ly;
	dp.z = lz;
	dp.w = lw;
	dp.h = lh;
	dp.rot = lrot;
	dp.flipX = lflipX;
	dp.flipY = lflipY;
	dp.alpha = lAlpha;
	dp.doBlend = ldoBlend;
	dp.color = lColor;

	return draw2D(dp);
}
//-------------------------------------------------------------------------------
bool CobraScreen::draw2D(const DrawParams2D& dp)
{

	if (!dp.image || !dp.image->getHandle() || mShaderFailed ) {
		//Log("invalid image or image handle!\n");
		return false;
	}

	glUseProgram(mDefaultShaderProgram);

    // update the projection
	glUniformMatrix4fv(mProjLoc, 1, GL_FALSE, mOrtho);

	// update the model
	float model[16];

	glUniform2f(mFlipLoc, dp.flipX ? -1.f : 1.f, dp.flipY ? -1.f : 1.f);

	// FIXME cleanup
	if ( dp.horizontalScrollSpeed != 0.f )
	{
		//FIXME this should be done in main loop!
		float currentTime = SDL_GetTicks() / 1000.0f;
		// Calculate total offset based on time and speed
		float totalOffset = currentTime * dp.horizontalScrollSpeed;
		// Send the offset to the shader
		glUniform1f(mTimeLoc, totalOffset);
	}
 //

	calculateModelMatrix(dp.x, dp.y, -dp.z, dp.rot, dp.w, dp.h, model);
	glUniformMatrix4fv(mModelLoc, 1, GL_FALSE, model);

	glDisable(GL_CULL_FACE); // Safety first!


	// doBlend disabled --- under investigation
	if ( dp.doBlend )
	{
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	}
	glUniform4f(mTintLoc, dp.color.a, dp.color.g, dp.color.b, dp.color.a);


	if (dp.alpha > 0.0f) {
		glUniform1f(mAlphaLoc, dp.alpha);
	}


    int aCols = dp.image->getCols();
	int aRows = dp.image->getRows();

    int maxCells =  aCols * aRows;
	Uint32 lImgId =  dp.imgId % maxCells ; //failsave imgid

	float texW = 1 / (float) aCols;
	float texH = 1 / (float) aRows;

    int aColIdx = lImgId  % aCols;
	int aRowIdx = lImgId  / aCols;

 	float texLeft   = (float)aColIdx * texW;
    // float texRight  = texLeft + texW;
    float texTop    = (float)aRowIdx * texH;
    // float texBottom = texTop  + texH;

	// updateQuadData(w, h, texLeft, texRight, texTop, texBottom, mVBO);

	// Get uniform locations (do this once during setup for efficiency)
	glUniform2f(mTexOffsetLoc, texLeft, texTop);
	glUniform2f(mTexSizeLoc, texW, texH); // Pass the width/height of the tile in UV space


	glBindVertexArray(mVAO); // Binds the recipe
	glBindTexture(GL_TEXTURE_2D, dp.image->getHandle());
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);


	if (dp.doBlend)
		glDisable(GL_BLEND);


	return true;
}
