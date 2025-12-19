#ifndef COBRA_SDL3
#error "SDL3 only"
#endif

//-----------------------------------------------------------------------------
// cobraSDL TestBed
//-----------------------------------------------------------------------------
#include "cobraSDL/cobraMain.h"
#include "cobraSDL/cobraBitmapFont.h"
#include "cobraSDL/misc.h"
#include <cobraRender2D.h>
#include <cobraInput.h>

class TestBed : public CobraMain
{
    typedef CobraMain Parent;
private:
    CobraInput mInput;

    CobraTexture* mFontTex = nullptr;
    CobraTexture* mBackgroundTex = nullptr;
    cobraBitmapFont* mStatusLabel = nullptr;

public:
    bool Initialize() override
    {
        if (!Parent::Initialize()) return false;

        // Use a monospace font from local art.
        mFontTex = loadTexture("art/fonts/monoSpace_13x28.bmp", 10, 10, false);
        if (!mFontTex)
            return false;

        mBackgroundTex = loadTexture("art/background.bmp", 1, 1, false);


        mStatusLabel = new cobraBitmapFont(mFontTex, getScreen());
        //mStatusLabel->set("Player X turn", 10, 10, 26, 32, 0.9f, 0.9f, 1.f, 1.f);
        mStatusLabel->set("...STATUS....", getScreen()->getCenterX(), 50, 26, 32, { 0.9f, 0.9f, 1.f, 1.f} );
        mStatusLabel->setAlign(FontAlign_Center);
        mStatusLabel->setLayer(0.05f);
        mStatusLabel->getDrawParams().isGuiElement = true;
        queueObject(mStatusLabel);


        // --- Input Mapping Setup ---

        // Movement (Arrows)
        mInput.bindKey("MoveLeft",  SDL_SCANCODE_LEFT);
        mInput.bindKey("MoveRight", SDL_SCANCODE_RIGHT);
        mInput.bindKey("MoveUp",    SDL_SCANCODE_UP);
        mInput.bindKey("MoveDown",  SDL_SCANCODE_DOWN);

        // Zoom (Page keys and +/-)
        // Note: SDL_SCANCODE_EQUALS is the key usually physically associated with '+'
        mInput.bindKey("ZoomIn",    SDL_SCANCODE_PAGEUP);
        mInput.bindKey("ZoomIn",    SDL_SCANCODE_EQUALS);

        mInput.bindKey("ZoomOut",   SDL_SCANCODE_PAGEDOWN);
        mInput.bindKey("ZoomOut",   SDL_SCANCODE_MINUS);


        // Mouse bindings
        // mInput.bindMouse("ZoomIn", SDL_BUTTON_LEFT); // Zoom in on Left Click
        // mInput.bindMouse("ZoomOut", SDL_BUTTON_RIGHT); // Move up on Right Click


        return true;
    }

    void Deinitialize() override
    {
        Parent::Deinitialize();
    }

    void onKeyEvent(SDL_KeyboardEvent event) override
    {


        bool isKeyUp = (event.type == SDL_EVENT_KEY_UP);
        SDL_Keymod mods = event.mod;
        SDL_Keycode key = event.key;


        (void)mods;

        if (!isKeyUp)
            return;

        switch (key) {
            case SDLK_ESCAPE:
                TerminateApplication();
                break;

            // case SDLK_PAGEUP:
            // case SDLK_PLUS:  Render2D.getCamera()->moveZoom(0.01f);      break;
            //
            // case SDLK_PAGEDOWN:
            // case SDLK_MINUS: Render2D.getCamera()->moveZoom(-0.01f);     break;

            default:
                break;
        }
    }

    void onMouseButtonEvent(SDL_MouseButtonEvent event) override
    {
        bool isDown = event.down;
        Uint8 button = event.button;

        if (!isDown)
            return;
        if (button != SDL_BUTTON_LEFT)
            return;

        Log("Click at %d %d", getStatus().MouseX, getStatus().MouseY);
    }
    //--------------------------------------------------------------------------------------
    void onEvent(SDL_Event event) override
    {
            if (event.type == SDL_EVENT_MOUSE_WHEEL) {
                // Zoom speed is usually much higher for the wheel
                float scrollZoom = event.wheel.y *  0.001f  * getFrameTime();
                Render2D.getCamera()->moveZoom(scrollZoom);
            }

    }
    //--------------------------------------------------------------------------------------
    void Update(const double& dt) override
    {
        const float camSpeed  = 0.1f * getFrameTime();
        const float zoomSpeed = 0.0001f  * getFrameTime();


        // Handle Camera Movement
        if (mInput.isActionActive("MoveLeft"))  Render2D.getCamera()->move({-camSpeed, 0.0f});
        if (mInput.isActionActive("MoveRight")) Render2D.getCamera()->move({ camSpeed, 0.0f});
        if (mInput.isActionActive("MoveUp"))    Render2D.getCamera()->move({ 0.0f,  camSpeed});
        if (mInput.isActionActive("MoveDown"))  Render2D.getCamera()->move({ 0.0f, -camSpeed});

        // Handle Camera Zooming
        if (mInput.isActionActive("ZoomIn"))    Render2D.getCamera()->moveZoom(zoomSpeed);
        if (mInput.isActionActive("ZoomOut"))   Render2D.getCamera()->moveZoom(-zoomSpeed);

        // debug text:
        mStatusLabel->setCaption("cam pos:%4.1f,%4.1f zoom:%4.2f"
            , Render2D.getCamera()->getPosition().x, Render2D.getCamera()->getPosition().y
            , Render2D.getCamera()->getZoom()
        );
    }

    void onDraw() override
    {

        if (mBackgroundTex)
        {
            //FIXME uglyDraw2DStretch
            Render2D.uglyDraw2DStretch(
                mBackgroundTex, 0,
                getScreen()->getCenterX(),
                getScreen()->getCenterY(),
                0.95f,
                getScreen()->getWidth(),
                getScreen()->getHeight(),
                0.f, false, false, 0.0f, false);
        }


        for (S32 i = 20 ; i < 100; i+=10 )
            Render2D.drawCircle(getScreen()->getCenterX(),getScreen()->getCenterY(),i);

        Render2D.drawRect(100,100,200,200, { 0.3f, 0.3f,0.3f,0.7f});
        Render2D.drawRect(200,200,300,300, { 1.f, 0.f,0.f,1.f}, false);
        Render2D.drawLine(0,0,100,100, { 1.f, 0.3f,0.3f,1.f});

        // drawTriangle(Point3F p1, Point3F p2, Point3F p3, const Color4F& color, bool filled = true);
        Render2D.drawTriangle( { 600,0 }, { 650, 20 }, { 400, 200 }, cl_Blue, false);

    }

};

int main(int argc, char** argv)
{
    (void)argc; (void)argv;
    TestBed* game = new TestBed();
    game->mSettings.Caption = "TestBed";
    game->Execute();
    SAFE_DELETE(game);
    return 0;
}
