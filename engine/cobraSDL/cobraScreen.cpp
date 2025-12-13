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

#include <cctype>
#include <cinttypes>
#include <algorithm>
#include <math.h>
#include <vector>
#include <cstdio>
#include <cstring>

#include "cobraScreen.h"
#include "cobra2DOpenGL.h"
#include "errorlog.h"

#define LOAD_GL_PROC(type, name) \
    name = reinterpret_cast<type>(SDL_GL_GetProcAddress(#name)); \
    if (!name) { Log("Failed to load GL function %s", #name); return false; }

static Mat4Simple Mat4Identity() {
    Mat4Simple r = {};
    r.m[0] = r.m[5] = r.m[10] = r.m[15] = 1.f;
    return r;
}
static Mat4Simple Mat4Ortho(float left, float right, float bottom, float top, float znear, float zfar) {
    Mat4Simple r = {};
    r.m[0]  = 2.f / (right - left);
    r.m[5]  = 2.f / (top - bottom);
    r.m[10] = -2.f / (zfar - znear);
    r.m[15] = 1.f;
    r.m[12] = - (right + left) / (right - left);
    r.m[13] = - (top + bottom) / (top - bottom);
    r.m[14] = - (zfar + znear) / (zfar - znear);
    return r;
}
static Mat4Simple Mat4Mul(const Mat4Simple& a, const Mat4Simple& b) {
    Mat4Simple r = {};
    for (int row=0; row<4; ++row)
        for (int col=0; col<4; ++col)
            r.m[col + row*4] =
                a.m[0 + row*4]*b.m[col+0] +
                a.m[1 + row*4]*b.m[col+4] +
                a.m[2 + row*4]*b.m[col+8] +
                a.m[3 + row*4]*b.m[col+12];
    return r;
}
static Mat4Simple Mat4Translate(float x,float y,float z){
    Mat4Simple r = Mat4Identity();
    r.m[12]=x; r.m[13]=y; r.m[14]=z;
    return r;
}
static Mat4Simple Mat4RotateZ(float rad){
    Mat4Simple r = Mat4Identity();
    float c = cosf(rad), s = sinf(rad);
    r.m[0]=c; r.m[4]=-s; r.m[1]=s; r.m[5]=c;
    return r;
}

static int ParseGLSLVersion(const char* versionStr) {
    // Converts "4.60" -> 460, "OpenGL ES GLSL ES 3.00" -> 300, etc.
    if (!versionStr)
        return 0;
    const char* p = versionStr;
    while (*p && !std::isdigit(static_cast<unsigned char>(*p))) {
        ++p;
    }
    int major = 0, minor = 0;
    if (std::sscanf(p, "%d.%d", &major, &minor) == 2) {
        return major * 100 + minor;
    }
    if (std::sscanf(p, "%d", &major) == 1) {
        // Handles strings like "300 es"
        if (major >= 100 && major < 1000)
            return major;
        return major * 100;
    }
    return 0;
}

static PFNGLGENVERTEXARRAYSPROC        pglGenVertexArrays = NULL;
static PFNGLBINDVERTEXARRAYPROC        pglBindVertexArray = NULL;
static PFNGLGENBUFFERSPROC             pglGenBuffers = NULL;
static PFNGLBINDBUFFERPROC             pglBindBuffer = NULL;
static PFNGLBUFFERDATAPROC             pglBufferData = NULL;
static PFNGLBUFFERSUBDATAPROC          pglBufferSubData = NULL;
static PFNGLDELETEBUFFERSPROC          pglDeleteBuffers = NULL;
static PFNGLDELETEVERTEXARRAYSPROC     pglDeleteVertexArrays = NULL;
static PFNGLENABLEVERTEXATTRIBARRAYPROC pglEnableVertexAttribArray = NULL;
static PFNGLVERTEXATTRIBPOINTERPROC    pglVertexAttribPointer = NULL;
static PFNGLCREATESHADERPROC           pglCreateShader = NULL;
static PFNGLSHADERSOURCEPROC           pglShaderSource = NULL;
static PFNGLCOMPILESHADERPROC          pglCompileShader = NULL;
static PFNGLGETSHADERIVPROC            pglGetShaderiv = NULL;
static PFNGLGETSHADERINFOLOGPROC       pglGetShaderInfoLog = NULL;
static PFNGLCREATEPROGRAMPROC          pglCreateProgram = NULL;
static PFNGLATTACHSHADERPROC           pglAttachShader = NULL;
static PFNGLLINKPROGRAMPROC            pglLinkProgram = NULL;
static PFNGLGETPROGRAMIVPROC           pglGetProgramiv = NULL;
static PFNGLGETPROGRAMINFOLOGPROC      pglGetProgramInfoLog = NULL;
static PFNGLDELETEPROGRAMPROC          pglDeleteProgram = NULL;
static PFNGLDELETESHADERPROC           pglDeleteShader = NULL;
static PFNGLUSEPROGRAMPROC             pglUseProgram = NULL;
static PFNGLGETUNIFORMLOCATIONPROC     pglGetUniformLocation = NULL;
static PFNGLBINDATTRIBLOCATIONPROC     pglBindAttribLocation = NULL;
static PFNGLUNIFORMMATRIX4FVPROC       pglUniformMatrix4fv = NULL;
static PFNGLUNIFORM4FPROC              pglUniform4f = NULL;
static PFNGLUNIFORM1IPROC              pglUniform1i = NULL;
static PFNGLUNIFORM1FPROC              pglUniform1f = NULL;
PFNGLGENERATEMIPMAPPROC               pglGenerateMipmap = NULL;
static PFNGLACTIVETEXTUREPROC         pglActiveTexture = NULL;
static PFNGLGETSHADERSOURCEPROC       pglGetShaderSource = NULL;
static PFNGLISSHADERPROC              pglIsShader = NULL;

static bool LoadGLFunctions()
{
    LOAD_GL_PROC(PFNGLGENVERTEXARRAYSPROC, pglGenVertexArrays);
    LOAD_GL_PROC(PFNGLBINDVERTEXARRAYPROC, pglBindVertexArray);
    LOAD_GL_PROC(PFNGLGENBUFFERSPROC, pglGenBuffers);
    LOAD_GL_PROC(PFNGLBINDBUFFERPROC, pglBindBuffer);
    LOAD_GL_PROC(PFNGLBUFFERDATAPROC, pglBufferData);
    LOAD_GL_PROC(PFNGLBUFFERSUBDATAPROC, pglBufferSubData);
    LOAD_GL_PROC(PFNGLDELETEBUFFERSPROC, pglDeleteBuffers);
    LOAD_GL_PROC(PFNGLDELETEVERTEXARRAYSPROC, pglDeleteVertexArrays);
    LOAD_GL_PROC(PFNGLENABLEVERTEXATTRIBARRAYPROC, pglEnableVertexAttribArray);
    LOAD_GL_PROC(PFNGLVERTEXATTRIBPOINTERPROC, pglVertexAttribPointer);
    LOAD_GL_PROC(PFNGLCREATESHADERPROC, pglCreateShader);
    LOAD_GL_PROC(PFNGLSHADERSOURCEPROC, pglShaderSource);
    LOAD_GL_PROC(PFNGLCOMPILESHADERPROC, pglCompileShader);
    LOAD_GL_PROC(PFNGLGETSHADERIVPROC, pglGetShaderiv);
    LOAD_GL_PROC(PFNGLGETSHADERINFOLOGPROC, pglGetShaderInfoLog);
    LOAD_GL_PROC(PFNGLCREATEPROGRAMPROC, pglCreateProgram);
    LOAD_GL_PROC(PFNGLATTACHSHADERPROC, pglAttachShader);
    LOAD_GL_PROC(PFNGLLINKPROGRAMPROC, pglLinkProgram);
    LOAD_GL_PROC(PFNGLGETPROGRAMIVPROC, pglGetProgramiv);
    LOAD_GL_PROC(PFNGLGETPROGRAMINFOLOGPROC, pglGetProgramInfoLog);
    LOAD_GL_PROC(PFNGLDELETEPROGRAMPROC, pglDeleteProgram);
    LOAD_GL_PROC(PFNGLDELETESHADERPROC, pglDeleteShader);
    LOAD_GL_PROC(PFNGLUSEPROGRAMPROC, pglUseProgram);
    LOAD_GL_PROC(PFNGLGETUNIFORMLOCATIONPROC, pglGetUniformLocation);
    LOAD_GL_PROC(PFNGLBINDATTRIBLOCATIONPROC, pglBindAttribLocation);
    LOAD_GL_PROC(PFNGLUNIFORMMATRIX4FVPROC, pglUniformMatrix4fv);
    LOAD_GL_PROC(PFNGLUNIFORM4FPROC, pglUniform4f);
    LOAD_GL_PROC(PFNGLUNIFORM1IPROC, pglUniform1i);
    LOAD_GL_PROC(PFNGLUNIFORM1FPROC, pglUniform1f);
    LOAD_GL_PROC(PFNGLGENERATEMIPMAPPROC, pglGenerateMipmap);
    LOAD_GL_PROC(PFNGLACTIVETEXTUREPROC, pglActiveTexture);
    LOAD_GL_PROC(PFNGLGETSHADERSOURCEPROC, pglGetShaderSource);
    LOAD_GL_PROC(PFNGLISSHADERPROC, pglIsShader);
    return true;
}
// XXTH_TEST >>>>>>>>>>><
//from GOOGLE AI!
#define GL_CHECK(stmt) do { \
stmt; \
GLenum err = glGetError(); \
if (err != GL_NO_ERROR) { \
    fprintf(stderr, "OpenGL error %04x, at %s:%i - for %s\n", err, __FILE__, __LINE__, #stmt); \
    /* You might want to break or exit here in a real application */ \
} \
} while (0)
// Function to compile a shader and check for errors
GLuint CompileShader(GLenum type, const char* source, const char* label) {
    // 1. Create the shader object
    GLuint shader = glCreateShader(type);
    GL_CHECK( glGetError() ); // Check error for glCreateShader()

    // 2. Attach the source code (expects an array of const GLchar*)
    // The 'source' variable is a const char*, so we pass its address
    GL_CHECK( glShaderSource(shader, 1, &source, NULL) ); // The 'count' is 1

    // 3. Compile the shader
    GL_CHECK( glCompileShader(shader) );

    // 4. Check for compilation success/errors
    GLint isCompiled = 0;
    GL_CHECK( glGetShaderiv(shader, GL_COMPILE_STATUS, &isCompiled) );

    if (isCompiled == GL_FALSE) {
        GLint maxLength = 0;
        GL_CHECK( glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &maxLength) );

        // The maxLength includes the NULL character
        std::vector<GLchar> errorLog(maxLength);
        GL_CHECK( glGetShaderInfoLog(shader, maxLength, &maxLength, &errorLog[0]) );

        fprintf(stderr, "Shader Compilation Error: %s\n", errorLog.data());

        // Don't leak the shader object
        GL_CHECK( glDeleteShader(shader) );
        return 0; // Return invalid ID
    }

    if (shader) {
        Log("SHADER IS OK! %s", source);
        Log("--------------------------");
    }


    return shader;
}

GLuint linkProgram(GLuint vertexShader, GLuint fragmentShader) {
    // 1. Create a program object
    GLuint program = glCreateProgram();
    GL_CHECK( glGetError() ); // Check error for glCreateProgram()

    // 2. Attach the compiled shaders
    GL_CHECK( glAttachShader(program, vertexShader) );
    GL_CHECK( glAttachShader(program, fragmentShader) );

    // 3. Link the program
    GL_CHECK( glLinkProgram(program) );

    // 4. Check for linking success/errors
    GLint isLinked = 0;
    GL_CHECK( glGetProgramiv(program, GL_LINK_STATUS, &isLinked) );

    if (isLinked == GL_FALSE) {
        GLint maxLength = 0;
        GL_CHECK( glGetProgramiv(program, GL_INFO_LOG_LENGTH, &maxLength) );

        std::vector<GLchar> infoLog(maxLength);
        // GL_CHECK( glGetProgramInfoLog(program, maxLength, &maxLength, &infoLog) );
        GL_CHECK( glGetProgramInfoLog(program, maxLength, &maxLength, infoLog.data()) );

        fprintf(stderr, "Shader Program Linking Error: %s\n", infoLog.data());

        // Don't leak resources
        GL_CHECK( glDeleteProgram(program) );
        return 0;
    }

    // 5. Optional: Detach shaders. The program object now holds the code.
    GL_CHECK( glDetachShader(program, vertexShader) );
    GL_CHECK( glDetachShader(program, fragmentShader) );

    // Optional: Delete the shader objects immediately.
    // They are internally referenced by the program until it is deleted.
    GL_CHECK( glDeleteShader(vertexShader) );
    GL_CHECK( glDeleteShader(fragmentShader) );

    return program;
}
// XXTH_TEST <<<<<<<<<<<<<<<<<<<
static GLuint CompileShader_ORIG(GLenum type, const char* src, const char* label)
{
    GLuint sh = 0;
    Log("pglCreateShader ptr=%p, pglShaderSource ptr=%p, pglGetShaderiv ptr=%p, pglIsShader ptr=%p for %s\n",
        (void*)pglCreateShader, (void*)pglShaderSource, (void*)pglGetShaderiv, (void*)pglIsShader,
        label ? label : "unknown");
    sh = pglCreateShader(type);
    Log("glCreateShader(%s, type=%d) returned handle=%u\n", label ? label : "unknown", (int)type, (unsigned int)sh);
    if (sh == 0) {
        GLenum err0 = glGetError();
        Log("glCreateShader returned 0 for %s (type=%d), glGetError=0x%04x\n",
            label ? label : "unknown", (int)type, (unsigned int)err0);
        return 0;
    }
    if (!sh) {
        GLenum err = glGetError();
        Log("glCreateShader failed for %s (type=%d), glGetError=0x%04x\n",
            label ? label : "unknown", (int)type, (unsigned int)err);
        return 0;
    }

    GLenum err = glGetError();
    if (err != GL_NO_ERROR) {
        Log("glGetError before shader source (%s): 0x%04x\n", label ? label : "unknown", (unsigned int)err);
    }

    GLboolean isShader = pglIsShader ? pglIsShader(sh) : 0;
    Log("Compiling shader %s (handle=%u, type=%d, glIsShader=%d)\n", label ? label : "unknown", (unsigned int)sh, (int)type, (int)isShader);

    pglShaderSource(sh, 1, &src, NULL);
    err = glGetError();
    if (err != GL_NO_ERROR) {
        Log("glGetError after glShaderSource (%s): 0x%04x\n", label ? label : "unknown", (unsigned int)err);
    }
    GLint srcLenBeforeCompile = 0;
    pglGetShaderiv(sh, GL_SHADER_SOURCE_LENGTH, &srcLenBeforeCompile);
    Log("GL_SHADER_SOURCE_LENGTH before compile (%s) = %d\n", label ? label : "unknown", (int)srcLenBeforeCompile);
    if (srcLenBeforeCompile == 0) {
        // Try again with explicit length in case null-termination was ignored.
        GLint explicitLen = (GLint)strlen(src);
        pglShaderSource(sh, 1, &src, &explicitLen);
        pglGetShaderiv(sh, GL_SHADER_SOURCE_LENGTH, &srcLenBeforeCompile);
        Log("Retry glShaderSource with explicit length=%d, new GL_SHADER_SOURCE_LENGTH=%d\n",
            (int)explicitLen, (int)srcLenBeforeCompile);
        if (srcLenBeforeCompile == 0) {
            // Try to read back the source to see if anything stuck.
            char smallBuf[256] = {0};
            GLsizei copied = 0;
            pglGetShaderSource(sh, sizeof(smallBuf)-1, &copied, smallBuf);
            Log("glGetShaderSource returned %d bytes before compile (%s): '%s'\n", (int)copied, label ? label : "unknown", smallBuf);
        }
    }

    pglCompileShader(sh);
    err = glGetError();
    if (err != GL_NO_ERROR) {
        Log("glGetError after glCompileShader (%s): 0x%04x\n", label ? label : "unknown", (unsigned int)err);
    }

    GLint status = 0;
    pglGetShaderiv(sh, GL_COMPILE_STATUS, &status);
    if (!status) {
        GLint infoLen = 0;
        pglGetShaderiv(sh, GL_INFO_LOG_LENGTH, &infoLen);
        if (infoLen < 1) infoLen = 512;
        std::vector<char> log(infoLen + 1, 0);
        GLsizei written = 0;
        pglGetShaderInfoLog(sh, (GLsizei)log.size(), &written, log.data());
        log.back() = '\0';

        GLint srcLenAfterCompile = 0;
        pglGetShaderiv(sh, GL_SHADER_SOURCE_LENGTH, &srcLenAfterCompile);
        const GLubyte* glsl = glGetString(GL_SHADING_LANGUAGE_VERSION);
        const char* stage = (type == GL_VERTEX_SHADER) ? "vertex" :
                            (type == GL_FRAGMENT_SHADER ? "fragment" : "shader");
        err = glGetError();
        GLint srcLen = 0;
        pglGetShaderiv(sh, GL_SHADER_SOURCE_LENGTH, &srcLen);
        if (srcLen > 0) {
            std::vector<char> srcDump(srcLen + 1, 0);
            GLsizei got = 0;
            pglGetShaderSource(sh, srcLen, &got, srcDump.data());
            Log("Retrieved shader source (%s), %d bytes:\n%s\n", label ? label : stage, (int)got, srcDump.data());
        }
        Log("Shader compile error (%s, %s, len=%d): %s\n",
            label ? label : "unknown", stage, (int)written, log.data());
        Log("Shader source (%s):\n%s\n", label ? label : stage, src ? src : "<null>");
        Log("GLSL version string: %s\n", glsl ? (const char*)glsl : "unknown");
        Log("GL_SHADER_SOURCE_LENGTH before compile=%d, after compile=%d, glGetError=0x%04x\n",
            (int)srcLenBeforeCompile, (int)srcLenAfterCompile, (unsigned int)err);
        if (err != GL_NO_ERROR) {
            Log("glGetError after compile: 0x%04x\n", (unsigned int)err);
        }
        pglDeleteShader(sh);
        return 0;
    }
    return sh;
}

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
// SDL3 returns SDL_bool (true on success, false on failure)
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
mShaderProgram = 0;
mQuadVao = 0;
mQuadVbo = 0;
mUniformProj = -1;
mUniformModel = -1;
mUniformColor = -1;
mProjMatrix = Mat4Identity();
mGLReady = false;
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



static int lGL_Context = SDL_GL_CONTEXT_PROFILE_CORE;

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
if (mWindow) {
	SDL_DestroyWindow(mWindow);
	mWindow = NULL;
}
        if (mQuadVbo) {
            pglDeleteBuffers(1, &mQuadVbo);
            mQuadVbo = 0;
        }
        if (mQuadVao) {
            pglDeleteVertexArrays(1, &mQuadVao);
            mQuadVao = 0;
        }
        if (mShaderProgram) {
            pglDeleteProgram(mShaderProgram);
            mShaderProgram = 0;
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


        if (!LoadGLFunctions()) {
            Log("Failed to load GL functions");
            return false;
        }

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	glViewport(0,0, getWidth(), getHeight());
	mProjMatrix = Mat4Ortho(0.f, (float)getWidth(), (float)getHeight(), 0.f, -1.f, 1.f);

	if (!setupGLPipeline())
		return false;
            pglUseProgram(mShaderProgram);
            pglUniformMatrix4fv(mUniformProj, 1, GL_FALSE, mProjMatrix.m);
            pglUseProgram(0);


	// mhh dont have SDL_Renderer SDL_SetRenderVSync()
	 if (!mVsync)
		SDL_GL_SetSwapInterval(0);

return true;
	}
	//-------------------------------------------------------------------------------
	bool CobraScreen::updateWindowSize(Uint32 lWidth, Uint32 lHeight)
	{
// Update viewport and projection for 2D rendering
if (mScaleScreen) {
	glViewport(0, 0, lWidth, lHeight);
} else {
	glViewport(0, 0, getWidth(), getHeight());
}

mScaleX = (float)lWidth / (float)getWidth();
mScaleY = (float)lHeight / (float)getHeight();

mProjMatrix = Mat4Ortho(0.f, (float)getWidth(), (float)getHeight(), 0.f, -1.f, 1.f);
if (mGLReady) {
        pglUseProgram(mShaderProgram);
        pglUniformMatrix4fv(mUniformProj, 1, GL_FALSE, mProjMatrix.m);
        pglUseProgram(0);
}

Log("updateWindowSize baseSize:(%d, %d) windowSize:(%d, %d) scale allowed: %d scaleX:%5.3f, scaleY=%5.3f",
		getWidth(), getHeight(), lWidth, lHeight
		, mScaleScreen, mScaleX, mScaleY);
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
    if (!img || !img->getHandle() || !mGLReady) {
        return false;
    }

    if (doBlend) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }

    int aCols = img->getCols();
    int aRows = img->getRows();
    int maxCells =  aCols * aRows;
    imgId =  imgId % maxCells;

    float texW = 1.0f / (float)aCols;
    float texH = 1.0f / (float)aRows;

    int aColIdx = imgId % aCols;
    int aRowIdx = imgId / aCols;

    float texLeft   = (float)aColIdx * texW;
    float texRight  = texLeft + texW;
    float texTop    = (float)aRowIdx * texH;
    float texBottom = texTop  + texH;

    if (flipX) std::swap(texLeft, texRight);
    if (flipY) std::swap(texTop, texBottom);

    float cx = (float)w / 2.f;
    float cy = (float)h / 2.f;

    float vertices[] = {
        // x, y, u, v
        -cx, -cy, texLeft,  texTop,
         cx, -cy, texRight, texTop,
         cx,  cy, texRight, texBottom,
        -cx, -cy, texLeft,  texTop,
         cx,  cy, texRight, texBottom,
        -cx,  cy, texLeft,  texBottom
    };

    Mat4Simple model = Mat4Identity();
    model = Mat4Mul(model, Mat4Translate(x, y, -z));
    if (rot != 0.f)
        model = Mat4Mul(model, Mat4RotateZ(rot * 0.01745329251994f));

    pglUseProgram(mShaderProgram);
    pglUniformMatrix4fv(mUniformProj, 1, GL_FALSE, mProjMatrix.m);
    pglUniformMatrix4fv(mUniformModel, 1, GL_FALSE, model.m);
    if (setWhiteColor)
        pglUniform4f(mUniformColor, 1.f, 1.f, 1.f, 1.f);
    else
        pglUniform4f(mUniformColor, 1.f, 1.f, 1.f, (lAlpha > 0.f ? lAlpha : 1.f));

    glActiveTexture(GL_TEXTURE0);
    glBindTexture( GL_TEXTURE_2D, img->getHandle() );

    pglBindVertexArray(mQuadVao);
    pglBindBuffer(GL_ARRAY_BUFFER, mQuadVbo);
    pglBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    pglBindVertexArray(0);
    pglUseProgram(0);

    return true;
}

//-------------------------------------------------------------------------------
//-------------------------------------------------------------------------------
bool CobraScreen::setupGLPipeline()
{
    const char* glVersionStr = (const char*)glGetString(GL_VERSION);
    const char* glslVersionStr = (const char*)glGetString(GL_SHADING_LANGUAGE_VERSION);
    const int glslVersion = ParseGLSLVersion(glslVersionStr);
    bool isES = (glVersionStr && strstr(glVersionStr, "OpenGL ES"));
    GLint major = 0, minor = 0;
    glGetIntegerv(GL_MAJOR_VERSION, &major);
    glGetIntegerv(GL_MINOR_VERSION, &minor);
    if (major == 0 && glVersionStr && glVersionStr[0] >= '0' && glVersionStr[0] <= '9') {
        major = glVersionStr[0] - '0';
        minor = (glVersionStr[2] >= '0' && glVersionStr[2] <= '9') ? glVersionStr[2] - '0' : 0;
    }

    Log("GL version: %s, GLSL: %s (parsed=%d)%s\n",
        glVersionStr ? glVersionStr : "unknown",
        glslVersionStr ? glslVersionStr : "unknown",
        glslVersion,
        isES ? " [ES]" : "");
    GLint profile = 0, flags = 0;
#ifdef GL_CONTEXT_PROFILE_MASK
    glGetIntegerv(GL_CONTEXT_PROFILE_MASK, &profile);
#endif
#ifdef GL_CONTEXT_FLAGS
    glGetIntegerv(GL_CONTEXT_FLAGS, &flags);
#endif
    Log("GL context profile mask=0x%x, flags=0x%x\n", (unsigned int)profile, (unsigned int)flags);

    const char* vsSrcDesktop330 =
        "#version 330 core\n"
        "layout(location = 0) in vec2 aPos;\n"
        "layout(location = 1) in vec2 aUV;\n"
        "uniform mat4 uProj;\n"
        "uniform mat4 uModel;\n"
        "out vec2 vUV;\n"
        "void main(){\n"
        "    vUV = aUV;\n"
        "    gl_Position = uProj * uModel * vec4(aPos, 0.0, 1.0);\n"
        "}\n";

    const char* fsSrcDesktop330 =
        "#version 330 core\n"
        "in vec2 vUV;\n"
        "uniform sampler2D uTex;\n"
        "uniform vec4 uColor;\n"
        "out vec4 FragColor;\n"
        "void main(){\n"
        "    vec4 tex = texture(uTex, vUV);\n"
        "    FragColor = tex * uColor;\n"
        "}\n";

    const char* vsSrcES300 =
        "#version 300 es\n"
        "precision mediump float;\n"
        "layout(location = 0) in vec2 aPos;\n"
        "layout(location = 1) in vec2 aUV;\n"
        "uniform mat4 uProj;\n"
        "uniform mat4 uModel;\n"
        "out vec2 vUV;\n"
        "void main(){\n"
        "    vUV = aUV;\n"
        "    gl_Position = uProj * uModel * vec4(aPos, 0.0, 1.0);\n"
        "}\n";

    const char* fsSrcES300 =
        "#version 300 es\n"
        "precision mediump float;\n"
        "in vec2 vUV;\n"
        "uniform sampler2D uTex;\n"
        "uniform vec4 uColor;\n"
        "out vec4 FragColor;\n"
        "void main(){\n"
        "    vec4 tex = texture(uTex, vUV);\n"
        "    FragColor = tex * uColor;\n"
        "}\n";

    const char* vsSrcDesktop150 =
        "#version 150\n"
        "in vec2 aPos;\n"
        "in vec2 aUV;\n"
        "uniform mat4 uProj;\n"
        "uniform mat4 uModel;\n"
        "out vec2 vUV;\n"
        "void main(){\n"
        "    vUV = aUV;\n"
        "    gl_Position = uProj * uModel * vec4(aPos, 0.0, 1.0);\n"
        "}\n";

    const char* fsSrcDesktop150 =
        "#version 150\n"
        "in vec2 vUV;\n"
        "uniform sampler2D uTex;\n"
        "uniform vec4 uColor;\n"
        "out vec4 FragColor;\n"
        "void main(){\n"
        "    vec4 tex = texture(uTex, vUV);\n"
        "    FragColor = tex * uColor;\n"
        "}\n";

    const char* vsSrcDesktop140 =
        "#version 140\n"
        "in vec2 aPos;\n"
        "in vec2 aUV;\n"
        "uniform mat4 uProj;\n"
        "uniform mat4 uModel;\n"
        "out vec2 vUV;\n"
        "void main(){\n"
        "    vUV = aUV;\n"
        "    gl_Position = uProj * uModel * vec4(aPos, 0.0, 1.0);\n"
        "}\n";

    const char* fsSrcDesktop140 =
        "#version 140\n"
        "in vec2 vUV;\n"
        "uniform sampler2D uTex;\n"
        "uniform vec4 uColor;\n"
        "out vec4 FragColor;\n"
        "void main(){\n"
        "    vec4 tex = texture(uTex, vUV);\n"
        "    FragColor = tex * uColor;\n"
        "}\n";

    const char* vsSrcDesktop130 =
        "#version 130\n"
        "in vec2 aPos;\n"
        "in vec2 aUV;\n"
        "uniform mat4 uProj;\n"
        "uniform mat4 uModel;\n"
        "out vec2 vUV;\n"
        "void main(){\n"
        "    vUV = aUV;\n"
        "    gl_Position = uProj * uModel * vec4(aPos, 0.0, 1.0);\n"
        "}\n";

    const char* fsSrcDesktop130 =
        "#version 130\n"
        "in vec2 vUV;\n"
        "uniform sampler2D uTex;\n"
        "uniform vec4 uColor;\n"
        "out vec4 FragColor;\n"
        "void main(){\n"
        "    vec4 tex = texture(uTex, vUV);\n"
        "    FragColor = tex * uColor;\n"
        "}\n";

    const char* vsSrc120 =
        "#version 120\n"
        "attribute vec2 aPos;\n"
        "attribute vec2 aUV;\n"
        "uniform mat4 uProj;\n"
        "uniform mat4 uModel;\n"
        "varying vec2 vUV;\n"
        "void main(){\n"
        "    vUV = aUV;\n"
        "    gl_Position = uProj * uModel * vec4(aPos, 0.0, 1.0);\n"
        "}\n";

    const char* fsSrc120 =
        "#version 120\n"
        "varying vec2 vUV;\n"
        "uniform sampler2D uTex;\n"
        "uniform vec4 uColor;\n"
        "void main(){\n"
        "    vec4 tex = texture2D(uTex, vUV);\n"
        "    gl_FragColor = tex * uColor;\n"
        "}\n";

    const char* vsSrcES100 =
        "#version 100\n"
        "attribute vec2 aPos;\n"
        "attribute vec2 aUV;\n"
        "uniform mat4 uProj;\n"
        "uniform mat4 uModel;\n"
        "varying vec2 vUV;\n"
        "void main(){\n"
        "    vUV = aUV;\n"
        "    gl_Position = uProj * uModel * vec4(aPos, 0.0, 1.0);\n"
        "}\n";

    const char* fsSrcES100 =
        "#version 100\n"
        "precision mediump float;\n"
        "varying vec2 vUV;\n"
        "uniform sampler2D uTex;\n"
        "uniform vec4 uColor;\n"
        "void main(){\n"
        "    vec4 tex = texture2D(uTex, vUV);\n"
        "    gl_FragColor = tex * uColor;\n"
        "}\n";

    struct ShaderVariant {
        const char* name;
        const char* vs;
        const char* fs;
        int minGLSL;       // scaled by 100 (330, 150, 120, etc.)
        bool bindAttribs;  // true when we need glBindAttribLocation (no layout qualifier)
        bool isES;
    };

    ShaderVariant desktopVariants[] = {
        { "330 core", vsSrcDesktop330, fsSrcDesktop330, 330, false, false },
        { "150",      vsSrcDesktop150, fsSrcDesktop150, 150, true,  false },
        { "140",      vsSrcDesktop140, fsSrcDesktop140, 140, true,  false },
        { "130",      vsSrcDesktop130, fsSrcDesktop130, 130, true,  false },
        { "120",      vsSrc120,        fsSrc120,        120, true,  false },
    };

    ShaderVariant esVariants[] = {
        { "300 es",   vsSrcES300, fsSrcES300, 300, false, true },
        { "100 es",   vsSrcES100, fsSrcES100, 100, true,  true },
    };

    // Force GLES variants when compiled against SDL3 on macOS, because the GL3 profile on macOS is strict and may reject core shaders.
#ifdef __APPLE__
    bool preferES = true;
#else
    bool preferES = isES;
#endif

    ShaderVariant* variants = preferES ? esVariants : desktopVariants;
    size_t variantCount = preferES ? (sizeof(esVariants)/sizeof(esVariants[0]))
                                   : (sizeof(desktopVariants)/sizeof(desktopVariants[0]));

    for (size_t i = 0; i < variantCount; i++) {
        ShaderVariant sv = variants[i];

        if (!preferES && glslVersion > 0 && glslVersion < sv.minGLSL) {
        Log("Skipping shader variant %s (requires GLSL %d, have %d)\n",
            sv.name, sv.minGLSL, glslVersion);
            continue;
        }

        Log("Trying shader variant: %s\n", sv.name);
        GLuint vs = CompileShader(GL_VERTEX_SHADER, sv.vs, sv.name);
        GLuint fs = CompileShader(GL_FRAGMENT_SHADER, sv.fs, sv.name);
        if (!vs || !fs) {
            if (vs) pglDeleteShader(vs);
            if (fs) pglDeleteShader(fs);
            continue;
        }



//XXTH TEST!!!

         GLuint mShaderProgram = linkProgram(vs, fs);
         if (mShaderProgram == 0) {
             Log( "Failed to link shader program. Exiting.\n");
             return false;
         } else {
             Log ("-------------- LINK OK!!! ------------------");
        }

        // mShaderProgram = pglCreateProgram();
        // pglAttachShader(mShaderProgram, vs);
        // pglAttachShader(mShaderProgram, fs);
        // if (sv.bindAttribs) {
        //     pglBindAttribLocation(mShaderProgram, 0, "aPos");
        //     pglBindAttribLocation(mShaderProgram, 1, "aUV");
        // }
        // pglLinkProgram(mShaderProgram);
        // GLint linked = 0;
        // pglGetProgramiv(mShaderProgram, GL_LINK_STATUS, &linked);
        // pglDeleteShader(vs);
        // pglDeleteShader(fs);
        // if (!linked) {
        //     char log[512];
        //     pglGetProgramInfoLog(mShaderProgram, sizeof(log), NULL, log);
        //     Log("Shader link error: %s", log);
        //     pglDeleteProgram(mShaderProgram);
        //     mShaderProgram = 0;
        //     continue;
        // }
//<<<< XXTH TEST
        mUniformProj = pglGetUniformLocation(mShaderProgram, "uProj");
        mUniformModel = pglGetUniformLocation(mShaderProgram, "uModel");
        mUniformColor = pglGetUniformLocation(mShaderProgram, "uColor");

        pglGenVertexArrays(1, &mQuadVao);
        pglGenBuffers(1, &mQuadVbo);
        pglBindVertexArray(mQuadVao);
        pglBindBuffer(GL_ARRAY_BUFFER, mQuadVbo);
        pglBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, NULL, GL_DYNAMIC_DRAW);
        pglEnableVertexAttribArray(0);
        pglVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 4, (void*)0);
        pglEnableVertexAttribArray(1);
        pglVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 4, (void*)(sizeof(float) * 2));
        pglBindVertexArray(0);

        pglUseProgram(mShaderProgram);
        pglUniform1i(pglGetUniformLocation(mShaderProgram, "uTex"), 0);
        pglUseProgram(0);

        mGLReady = true;
        Log("Using shader variant: %s", sv.name);
        return true;
    }

    Log("Failed to build any shader (GL version: %s)", glVersionStr ? glVersionStr : "unknown");
    return false;
}
