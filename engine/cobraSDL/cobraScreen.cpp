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

#ifdef __EMSCRIPTEN__
	#include <GLES3/gl3.h>
	#include <emscripten.h>
	#include <emscripten/html5.h>
	#include <emscripten/em_js.h>
#else
	#include <GL/glew.h>
#endif

#ifdef COBRA_SDL3
	#include <SDL3/SDL.h>
#else
	#include <SDL2/SDL.h>
#endif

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
		mWindow		 = NULL;
	    mScreenMode  = lVM;
		setWidth(1152);
		setHeight(648);
	    mColor_depth = 32;
	    mFullScreen	 = false;
		mVsync		 = true;  // better use minDT!
		mScaleScreen = true; // Scale the screen when resized
	    mFsaa		 = 0;    // XXTH not used anymore

	    mCaption 	 = "cobraSDL";
		mScaleX 	 = 1.f;
		mScaleY		 = 1.f;
		mMinWindowSize = { 320, 200 };


 	    mScreenFlags = SDL_WINDOW_OPENGL;
		mScreenFlags |= SDL_WINDOW_RESIZABLE ;

		mDefaultShaderProgram = mVBO = mVAO = mEBO = 0;
		mModelLoc = mProjLoc = mTintLoc = mAlphaLoc = mFlipLoc = 0;
		mTimeLoc = 0;
		mTexOffsetLoc = mTexSizeLoc = 0;


#ifdef __EMSCRIPTEN__
		static int lGL_Context = SDL_GL_CONTEXT_PROFILE_ES;
		static int lGL_MajorVersion = 3;
		static int lGL_MinorVersion = 0;
#else
		static int lGL_Context = SDL_GL_CONTEXT_PROFILE_CORE;
		static int lGL_MajorVersion = 3;
		static int lGL_MinorVersion = 3;
#endif

		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, lGL_MajorVersion);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, lGL_MinorVersion);
		SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,  lGL_Context);
		SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
		SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

	}
	//-------------------------------------------------------------------------------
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
	//FIXME should be in an extra file ... cleanup...

//-------------------------------------------------------------------------------

	bool CobraScreen::toggleFullScreen()
	{
		S32 windowFlags = SDL_GetWindowFlags(mWindow);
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
		S32 mode = targetFullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0;
		bool lResultBool = (SDL_SetWindowFullscreen(mWindow, mode) == 0);
		#endif

		if (!lResultBool)
		{
			Log("Failed to toggle FullScreen !\n");
			return false;
		}

		mFullScreen = targetFullscreen;


		return true;
	}
	//-------------------------------------------------------------------------------
	void CobraScreen::setVSync(const bool& lEnabled)
	{
		mVsync = lEnabled;
		#ifdef __EMSCRIPTEN__
		// On Web, ALWAYS use 1.
		// This uses requestAnimationFrame, matches monitor Hz, and kills the warning.
		SDL_GL_SetSwapInterval(1);
		Log("Emscripten: Forced VSync (requestAnimationFrame) enabled for performance.\n");
		#else
		// Desktop behavior remains unchanged
		if (!mVsync) {
			SDL_GL_SetSwapInterval(0);
			Log("Vertical sync is disabled.\n");
		} else {
			SDL_GL_SetSwapInterval(1);
			Log("Vertical sync is enabled.\n");
		}
		#endif

	}
	//-------------------------------------------------------------------------------
	bool  CobraScreen::prepareMode(const S_Settings& lSettings )
	{

		// if(!mScreen->prepareMode(mSettings.ScreenWidth,mSettings.ScreenHeight, mSettings.FullScreen, mSettings.Vsync, mSettings.Fsaa))
		setWidth(lSettings.ScreenWidth);
		setHeight(lSettings.ScreenHeight);
	    mColor_depth = 32;
		mFullScreen	 = lSettings.FullScreen;
		mVsync = lSettings.Vsync;
		mFsaa		 = lSettings.Fsaa;
		mMinWindowSize = lSettings.minWindowSize;


		return true;
	}
	//-------------------------------------------------------------------------------
	bool CobraScreen::init()
	{
		S32 sdlflags = mScreenFlags;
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
			 Log("CRITICAL: Failed to create the SDL Window: %s\n", SDL_GetError());
			 return false;
		}

		SDL_SetWindowSize(mWindow,getWidth(),getHeight());
		SDL_SetWindowMinimumSize(mWindow, mMinWindowSize.x, mMinWindowSize.y);


		  mGL_Context = SDL_GL_CreateContext(mWindow);

		 if (!mGL_Context) {
			 Log("CRITICAL:  Failed to create the OpenGL Context: %s\n", SDL_GetError());
			 return false;
		}

		//XXTH_MODERN
#ifndef __EMSCRIPTEN__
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
#endif //__EMSCRIPTEN__

		//************ DEFAULT VM_OPENGL2D ********
		if (mScreenMode == VM_OPENGL2D) {

			glViewport(0, 0, getWidth(), getHeight());
			glEnable(GL_BLEND);
			glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

			// Smoothing (Optional)
			// glEnable(GL_LINE_SMOOTH);
			// glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);


		} else if (mScreenMode == VM_OPENGL) {

			Log("Error ScreenMode VM_OPENGL (%d) not implemented !\n", mScreenMode);

		} else {
			Log("Error ScreenMode %d not implemented !\n", mScreenMode);
		}


		if (!loadDefaultShader())
		{
			mShaderFailed = true; // handled with getVideoFailed
			return false;
		} else {
			mShaderFailed = false;
		}

		// Set the projection once (or when window resizes)
		createOrthoMatrix(0.0f, getWidth(), getHeight(), 0.0f, -100.0f, 100.0f, mOrtho);

#ifdef __EMSCRIPTEN__
		// emscripten_set_fullscreenchange_callback(EMSCRIPTEN_EVENT_TARGET_DOCUMENT, NULL, EM_TRUE, on_fullscreen_change);
#endif

		return true;
	}
	//-------------------------------------------------------------------------------
	bool CobraScreen::updateWindowSize(S32 lWidth, S32 lHeight)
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

			//update
			createOrthoMatrix(0.0f, getWidth(), getHeight(), 0.0f, -100.0f, 100.0f, mOrtho);


			// dLog("------------- CobraScreen::updateWindowSize --------------- \n");
			// dLog(" New size is %d,%d\n", lWidth, lHeight);
			// dLog(" ScreenSize  %d,%d\n", getWidth(), getHeight());
			// dLog(" Mouse scale is  %4.2f,%4.2f\n", mScaleX, mScaleY);
			// dLog("---------------------------- \n");


		} else /*if (mScreenMode == VM_OPENGL)*/ {
			// not implemented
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
			Log("Failed to set Window Title!!!\n");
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
			Log("Cant set Icon, init Window first!\n");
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
			Log("Cant set cursor, init Window first!\n");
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

#ifdef __EMSCRIPTEN__
#define GLSL_VERSION "#version 300 es\n precision highp float;\n"
#else
#define GLSL_VERSION "#version 330 core\n"
#endif


const char* vertexShaderSource = GLSL_VERSION
"layout (location = 0) in vec3 aPos;\n"
"layout (location = 1) in vec2 aTexCoord;\n"
"out vec2 TexCoord;\n"
"uniform mat4 model;\n"
"uniform mat4 projection;\n"
"void main() {\n"
"   gl_Position = projection * model * vec4(aPos, 1.0);\n"
"   TexCoord = aTexCoord;\n"
"}\0";

const char* fragmentShaderSource = GLSL_VERSION
"out vec4 FragColor;\n"
"in vec2 TexCoord;\n"
"uniform sampler2D ourTexture;\n"
"uniform vec4 uTint;\n"
"uniform float uAlphaThreshold;\n"
"uniform vec2 uTexOffset;\n"
"uniform vec2 uTexSize;\n"
"uniform vec2 uFlip;\n"
"uniform float uTime;\n"
"void main() {\n"
"	 vec2 finalUV = uTexOffset + (TexCoord * uTexSize);\n"
"    \n"

// --- ADDED: Apply the scrolling offset ---
// We only modify the X (U) coordinate here for horizontal scroll
"    finalUV.x += uTime;\n"

// --- Apply the UV Flip ---
// "    if (uFlip.x < 0.0) finalUV.x = 1.0 - finalUV.x;\n"
// "    if (uFlip.y < 0.0) finalUV.y = 1.0 - finalUV.y;\n"
"finalUV = mix(finalUV, 1.0 - finalUV, step(uFlip, vec2(0.0)));\n"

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
		0, 1, 3,
		1, 2, 3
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

	return true;
}
//-------------------------------------------------------------------------------
bool CobraScreen::uglyDraw2DStretch (
		CobraTexture* limg,
		const S32& limgId,
		const float& lx,
		const float& ly,
		const float& lz,
		const S32& lw,
		const S32& lh,
		const float& lrot,
		const bool& lflipX,
		const bool& lflipY,
		const F32& lAlpha,  	// = 0.1f,
		const bool& ldoBlend ,  //=false,
		const Color4f& lColor   //= { 1.0f, 1.0f, 1.0f, 1.0f }
	)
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
    //update the projection
	glUniformMatrix4fv(mProjLoc, 1, GL_FALSE, mOrtho);

	// update the model
	float model[16];

	glUniform2f(mFlipLoc, dp.flipX ? -1.f : 1.f, dp.flipY ? -1.f : 1.f);

	if ( dp.horizontalScrollSpeed != 0.f )
	{
		float totalOffset = getGameTime() * dp.horizontalScrollSpeed;
		// Send the offset to the shader
		glUniform1f(mTimeLoc, totalOffset);
	} else {
		glUniform1f(mTimeLoc, 0.f);
	}

	calculateModelMatrix(dp.x, dp.y, -dp.z, dp.rot, dp.w, dp.h, model);
	glUniformMatrix4fv(mModelLoc, 1, GL_FALSE, model);

	glDisable(GL_CULL_FACE); // Safety first!

	if ( dp.doBlend )
	{
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	}
	glUniform4f(mTintLoc, dp.color.r, dp.color.g, dp.color.b, dp.color.a);


	if (dp.alpha > 0.0f) {
		glUniform1f(mAlphaLoc, dp.alpha);
	}

	// setup texture position and size by imageID (lImgId)
	Vector2f lTexPosition, lTexSize;
	dp.image->getTextureRectById( dp.imgId, lTexPosition, lTexSize );
	glUniform2f(mTexOffsetLoc, lTexPosition.x, lTexPosition.y);
	glUniform2f(mTexSizeLoc, lTexSize.x, lTexSize.y ); // Pass the width/height of the tile in UV space


	glBindVertexArray(mVAO); // Binds the recipe
	glBindTexture(GL_TEXTURE_2D, dp.image->getHandle());
	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);


	if (dp.doBlend)
		glDisable(GL_BLEND);

	glUseProgram(0); //unload again ... for future use

	return true;
}
