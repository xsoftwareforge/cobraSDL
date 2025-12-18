#pragma once

// 1. Include the correct GL API header for the platform
#ifdef __EMSCRIPTEN__
#include <GLES3/gl3.h>
#else
#include <GL/glew.h>
#endif

// 2. Include SDL's OpenGL definitions (handles GL/gl.h, etc.)
#ifdef COBRA_SDL3
#include <SDL3/SDL_opengl.h>
#else
#include <SDL2/SDL_opengl.h>
#endif
