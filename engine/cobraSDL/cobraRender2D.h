//-----------------------------------------------------------------------------
// Copyright (c) 2012/2025 Ohmtal Game Studio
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
//
// Singelton: Render2D
//
//-----------------------------------------------------------------------------
#pragma once
#ifndef _COBRARENDER2D_H_
#define _COBRARENDER2D_H_

#include "cobraglobals.h"
#include "cobraTexture.h"
#include "cobraShader.h"
#include "cobraMesh.h"
#include "cobraCamera.h"

struct DrawParams2D {
    CobraTexture* image = nullptr;
    S32 imgId = 0;
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    S32 w = 0;
    S32 h = 0;
    float rot = 0.0f;
    bool flipX = false;
    bool flipY = false;
    float alpha = 0.1f;
    bool doBlend = false;
    Color4F color = {1.0f, 1.0f, 1.0f, 1.0f};
    float horizontalScrollSpeed = 0.f;
};



class CobraRender2D {
private:
    bool mShaderFailed;

    CobraShader mDefaultShader;
    CobraShader mFlatShader;
    CobraMesh   mQuadMesh;
    CobraMesh   mLineMesh;


    CobraCamera* mActiveCamera = nullptr;
    CobraCamera* mDefaultCamera =  nullptr;;

    // orto setup for screen
    float mOrtho[16] = {0.0f};



public:
    static CobraRender2D& getInstance() {
        static CobraRender2D instance;
        return instance;
    }

    CobraRender2D(const CobraRender2D&) = delete;
    void operator=(const CobraRender2D&) = delete;

    bool init();
    void shutdown();

    // primitives
    void setupStatesForPrimitives();
    void drawLine(F32 x1, F32 y1, F32 x2, F32 y2, const Color4F& color);
    void drawRect(F32 x, F32 y, F32 w, F32 h, const Color4F& color, bool filled = false);
    void drawCircle(F32 cx, F32 cy, F32 radius, const Color4F& color, U32 segments = 32);

    //quad render
    // bool loadDefaultShader();
    void updateOrto(S32 width, S32 height);
    void beginFrame(); //CobraCamera* cam); //Camera
    bool draw2D(const DrawParams2D& dp);

    //wrapper for draw2D with ugly call ... parameters got added and added over time
    bool uglyDraw2DStretch(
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
        const F32& lAlpha = 0.1f,
        const bool& ldoBlend=false,
        const Color4F& lColor = { 1.0f, 1.0f, 1.0f, 1.0f }
    ) ;

    // CobraCamera

    void setCamera(CobraCamera* cam) { mActiveCamera = cam; }

private:
    CobraRender2D() : mShaderFailed(true) {}
    ~CobraRender2D() { shutdown(); } // Fallback cleanup
};

#define Render2D CobraRender2D::getInstance()

#endif
