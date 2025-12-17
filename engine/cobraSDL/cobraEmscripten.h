#if 0
/**
 * this file is only to backup the stuff i got NOT working
 * after hours trying to get webGL mobile fullScreen
 * work correctly.
 * First the rendering was wrong. When this was fixed i
 * found out i dont get the correct MousePosition to work
 *
 * <<<< i'am very tired now, if you find a misspell you can keep it
 *
 *
 * if i want to contiue in FishTankDemo:
 *
 * bash
 * source /etc/profile.d/emscripten.sh
 * cmake --build ../build_web/; emrun --no_browser index.html
 *
 * and reenable :
 *  emscripten_set_fullscreenchange_callback
 * in CobraScreen
 *
 */

#ifndef _COBRA_ENSCRIPTEN_
#define _COBRA_ENSCRIPTEN_

#ifdef __EMSCRIPTEN__
#include <GLES3/gl3.h>
#include <emscripten.h>
#include <emscripten/html5.h>
#include <emscripten/em_js.h>

// need global Screen for emscripten :(
CobraScreen* g_CobraScreen = nullptr;

//FIXME really ?? g_CobraScreen = this;


#ifdef __EMSCRIPTEN__

// 1. Create a C-bridge so JavaScript can talk to your C++ class
extern "C" {
    EMSCRIPTEN_KEEPALIVE
    void bridge_update_size(int w, int h) {
        if (g_CobraScreen)
        {
            g_CobraScreen->updateWindowSize(w,h);
            Log("Engine Viewport Updated to Landscape: %d, %d\n", w,h);
        }
    }
}

EM_JS(void, unlock_orientation, (), {
    if (screen.orientation && screen.orientation.unlock) {
        screen.orientation.unlock();
    }
});

EM_JS(void, lock_orientation_landscape, (int targetWidth, int targetHeight), {
    if (screen.orientation && screen.orientation.lock) {
        screen.orientation.lock('landscape-primary').then(function() {
            var canvas = document.getElementById('canvas');
            if (canvas) {
                canvas.width = targetWidth;
                canvas.height = targetHeight;
                canvas.style.width = "100vw";
                canvas.style.height = "100vh";
            }
            // 2. Call the C-bridge using the underscore prefix
            // this breaks my screen !!!
            // var rect = canvas.getBoundingClientRect();
            // _bridge_update_size(rect.width, rect.height);
            _bridge_update_size(targetWidth, targetHeight);

        }).catch(function(error) {
            Log("Lock failed:%s\n", error);
        });
    }
});

void restore_canvas_size()
{
    int w = g_CobraScreen->getWidth();
    int h = g_CobraScreen->getHeight();

    g_CobraScreen->updateWindowSize(w,h);
    Log("Engine Viewport restored to: %d, %d\n", w,h);

    emscripten_set_canvas_element_size("#canvas", w, h);

    // Reset CSS so it's not 100vw anymore
    EM_ASM({
        var canvas = document.getElementById('canvas');
        if (canvas) {
            canvas.style.width = $0 + 'px';
    canvas.style.height = $1 + 'px';
        }
    }, w, h);
}

void update_final_dimensions(void* userData) {
    //FIXME  i give up for today !!
    // mouse scale is wrong on landscape mobile device!

    // double cssW, cssH;
    // emscripten_get_element_css_size("#canvas", &cssW, &cssH);
    //
    // // Get your game's base internal size
    // int engineW = g_CobraScreen->getWidth();
    // int engineH = g_CobraScreen->getHeight();
    //
    // // Calculate the scale (Engine / CSS)
    // g_CobraScreen->setScaleX((float)engineW / (float)cssW);
    // g_CobraScreen->setScaleY((float)engineH / (float)cssH);
    //
    // Log(" Mouse scale set to  %4.2f,%4.2f\n", g_CobraScreen->getScaleX(), g_CobraScreen->getScaleY());

}

EM_BOOL on_fullscreen_change(int eventType, const EmscriptenFullscreenChangeEvent *e, void *userData) {
    if (e->isFullscreen)
    {

        // This makes the render normal but Click/Touch does not work
        int sw = e->screenWidth;
        int sh = e->screenHeight;
        if (sw < sh) { // Ensure landscape dimensions
            int temp = sw; sw = sh; sh = temp;
        }
        lock_orientation_landscape(sw, sh);

        emscripten_async_call(update_final_dimensions, NULL, 0);


    } else {
        unlock_orientation();
        restore_canvas_size();
    }
    return EM_TRUE;
}
#endif //__EMSCRIPTEN__


#endif // __EMSCRIPTEN__
#endif // _COBRA_ENSCRIPTEN_
#endif //0
