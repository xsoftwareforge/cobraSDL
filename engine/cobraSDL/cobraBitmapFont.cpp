#include "cobraBitmapFont.h"

#ifdef COBRA_SDL3
	#include <SDL3/SDL.h>
    #include <SDL3/SDL_opengl.h>
	#include <SDL3/SDL_opengles2.h>
#else
	#include <SDL2/SDL.h>
	#include <SDL2/SDL_opengl.h>
#endif
#include <stdio.h>

void cobraBitmapFont::setCaption(const char *szFormat, ...)
{
	va_list Arg;
	va_start(Arg,szFormat);
	vsprintf(mCaption, szFormat, Arg);
	va_end(Arg);
}



void cobraBitmapFont::Draw()
{
    int x = getX();
    int y = getY();

    for (int i = 0; i < strlen(mCaption); i++)
    {
        glColor4f( mR,mG,mB,mA); //FIXME old OPENGL !!
        getScreen()->draw2DStretch(
            getTexture() ,
            char(mCaption[i])-mStartChar,
            x, y,
            getLayer(),
            mCharWidth , mCharHeight,
            0, false, false, 0.1f, true, false);
        x += mCharWidth;
    }


}
