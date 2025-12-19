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
    S32 imgId = 0;   // frame
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;  //layer
    S32 w = 0;
    S32 h = 0;
    float rot = 0.0f; //rotation
    bool flipX = false;
    bool flipY = false;
    float alpha = 0.1f;
    bool doBlend = false;
    Color4F color = {1.0f, 1.0f, 1.0f, 1.0f};
    float horizontalScrollSpeed = 0.f;
    bool  isGuiElement = false; //not effected by camera

    CobraTexture* getTexture() { return image; }
    F32 getFrame() const { return imgId; }
    F32 getLayer() const { return z; }

    RectI getRectI() const {
        return {
              static_cast<S32>(x)
            , static_cast<S32>(y)
            , w
            , h
        };
    }

};

//batch rendering
struct RenderCommand {
    GLuint textureHandle;
    bool isGui;
    // We store the data needed to calculate vertices later
    DrawParams2D params;
};

struct PrimitiveCommand {
    enum Type { LINE, CIRCLE, TRIANGLE };
    Type type;
    Point3F points[3]; // Used for Triangle corners
    Point3F p1, p2;    // Used for Lines
    float radius;      // For circles
    U32 segments;
    Color4F color;
    bool filled;       // NEW: Toggle for Triangle fill mode
};



static const float IDENTITY_MATRIX[16] = {
    1,0,0,0,
    0,1,0,0,
    0,0,1,0,
    0,0,0,1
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

    // orto and viewmatrix setup for screen
    //  alignas => matrix is aligned for SIMD operations (webGL performance)
    alignas(16) float mOrtho[16] = {0.0f};
    alignas(16) float mCurrentCameraViewMatrix[16] {0.0f};;


    // ------  RENDER BATCH -------
    //batch rendering
    U32 mMaxSprites = DEFAULT_MAX_SPRITES;

    std::vector<RenderCommand> mCommandList;
    std::vector<PrimitiveCommand> mPrimitiveList;
    CobraTexture* mWhiteTextureWrapper;

    GLuint mWhiteTextureHandle;
    void renderCurrentBuffer(std::vector<Vertex2D>& vertexBuffer, GLuint texture, bool isGui);
    void appendSpriteToBuffer(std::vector<Vertex2D>& buffer, const DrawParams2D& dp) ;




public:
    static CobraRender2D& getInstance() {
        static CobraRender2D instance;
        return instance;
    }

    CobraRender2D(const CobraRender2D&) = delete;
    void operator=(const CobraRender2D&) = delete;

    bool init(U32 maxSprites = DEFAULT_MAX_SPRITES);
    void shutdown();

    // primitives
    void drawLine(F32 x1, F32 y1, F32 x2, F32 y2, const Color4F& color = cl_White);
    void executeDrawLine(const PrimitiveCommand& cmd);
    void drawRect(F32 x, F32 y, F32 w, F32 h, const Color4F& color = cl_White, bool filled = true);
    void drawCircle(F32 cx, F32 cy, F32 radius, const Color4F& color =cl_White, U32 segments = 32);
    void executeDrawCircle(const PrimitiveCommand& cmd);
    void drawTriangle(Point3F p1, Point3F p2, Point3F p3, const Color4F& color = cl_White, bool filled = true);
    void executeDrawTriangle(const PrimitiveCommand& cmd);

    //quad render
    // bool loadDefaultShader();
    void updateOrto(S32 width, S32 height);
    void beginFrame(); //CobraCamera* cam); //Camera

    // this batch the draws NOT draw
    bool draw2D(const DrawParams2D& dp);
    void renderBatch();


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
    CobraCamera* getCamera() { return mActiveCamera; }

    void setViewMatrix(const float* matrix) {
        memcpy(mCurrentCameraViewMatrix, matrix, sizeof(float) * 16);
    }


private:
    CobraRender2D() : mShaderFailed(true) {}
    ~CobraRender2D() { shutdown(); } // Fallback cleanup
};

#define Render2D CobraRender2D::getInstance()

#endif
