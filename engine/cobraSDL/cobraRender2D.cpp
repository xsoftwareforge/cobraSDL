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

#ifdef __EMSCRIPTEN__
#include <GLES3/gl3.h>
#else
#include <GL/glew.h>
#endif

#include <cmath>

#include "cobraRender2D.h"
#include "cobraShaderSources.h"
#include "cobraMath.h"
#include "errorlog.h"
#include "misc.h"
//-------------------------------------------------------------------------------
bool CobraRender2D::init() {
    // 1. Setup GL States
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // 2. Load Default Sprite Shader
    if (!mDefaultShader.load(vertexShaderSource, fragmentShaderSource)) {
        Log("CobraRender2D: Failed to load Default Sprite Shader");
        mShaderFailed = true;
        return false;
    }

    // 3. Load Flat Color Shader (for primitives)
    if (!mFlatShader.load(flatVertexShaderSource, flatFragmentShaderSource)) {
        Log("CobraRender2D: Failed to load Flat Color Shader");
        mShaderFailed = true;
        return false;
    }

    // 4. Create the Quad Mesh (The "Hackfest" is now clean)
    // We use your global Vertex struct
    Vertex quadVertices[] = {
        {{ 0.5f,  0.5f, 0.0f}, {1.0f, 1.0f}}, // Top Right
        {{ 0.5f, -0.5f, 0.0f}, {1.0f, 0.0f}}, // Bottom Right
        {{-0.5f, -0.5f, 0.0f}, {0.0f, 0.0f}}, // Bottom Left
        {{-0.5f,  0.5f, 0.0f}, {0.0f, 1.0f}}  // Top Left
    };

    U32 quadIndices[] = {
        0, 1, 3, // First Triangle
        1, 2, 3  // Second Triangle
    };

    // Initialize the static quad mesh
    mQuadMesh.createStatic(quadVertices, 4, quadIndices, 6);

    // Initialize the dynamic line mesh
    mLineMesh.createEmpty();


    mShaderFailed = false;
    Log("CobraRender2D: Initialized successfully.");
    return true;
}
//-------------------------------------------------------------------------------
void CobraRender2D::shutdown()
{
    // Only clean up if we aren't already shut down
    if (!mShaderFailed)
    {
        dLog("CobraRender2D: Cleaning up GPU resources...");

        // 1. Unload Shaders (calls glDeleteProgram internally)
        mDefaultShader.unload();
        mFlatShader.unload();

        // 2. Unload Meshes (calls glDeleteVertexArrays/Buffers internally)
        mQuadMesh.unload();

        // If you added a line mesh later:
        mLineMesh.unload();

        SAFE_DELETE(mDefaultCamera);
        mActiveCamera = nullptr;

        dLog("CobraRender2D: Shutdown complete.");

        // 3. Mark as uninitialized
        mShaderFailed = true;
    }
}
//-------------------------------------------------------------------------------
void CobraRender2D::drawLine(F32 x1, F32 y1, F32 x2, F32 y2, const Color4F& color) {
    if (mShaderFailed) return;

    Vertex lineVerts[2] = {
        {{ x1, y1, 0.0f }, {0.0f, 0.0f}},
        {{ x2, y2, 0.0f }, {0.0f, 0.0f}}
    };

    mFlatShader.use();
    mFlatShader.setVec4("uColor", color);
    mFlatShader.setMat4("projection", mOrtho);

    if (mActiveCamera) {
        mFlatShader.setMat4("view", mActiveCamera->getViewMatrix());
    } else {
        // Identity Matrix for view if no camera is active
        float identityView[16] = {
            1,0,0,0,
            0,1,0,0,
            0,0,1,0,
            0,0,0,1
        };
        mFlatShader.setMat4("view", identityView);
    }

    // Identity Matrix for model: coordinates (x1, y1) are already in pixels
    float identityModel[16] = {
        1,0,0,0,
        0,1,0,0,
        0,0,1,0,
        0,0,0,1
    };
    mFlatShader.setMat4("model", identityModel);

    // Update the dynamic VBO with the new points
    mLineMesh.updateDynamic(lineVerts, 2);

    glBindVertexArray(mLineMesh.getVAO());
    glDrawArrays(GL_LINES, 0, 2);
    glBindVertexArray(0);
}

//-------------------------------------------------------------------------------
void CobraRender2D::drawRect(F32 x, F32 y, F32 w, F32 h, const Color4F& color, bool filled) {
    if (!filled) {
        // Fallback for outlines (Legacy or LineMesh)
        return;
    }
    mFlatShader.use();
    mFlatShader.setMat4("projection", mOrtho);

    float model[16];
    // Adjust x and y to be the center of the rectangle, since the quad mesh is centered at (0,0).
    // The input x, y are assumed to be top-left.
    calculateModelMatrix(x + w * 0.5f, y + h * 0.5f, 0.0f, 0.0f, w, h, model);
    mFlatShader.setMat4("model", model);
    mFlatShader.setVec4("uColor", color);

    mQuadMesh.draw();
}

//-------------------------------------------------------------------------------
void CobraRender2D::drawCircle(F32 cx, F32 cy, F32 radius, const Color4F& color, U32 segments) {
    if (mShaderFailed) return;

    if (segments > 128) segments = 128; // Safety limit

    std::vector<Vertex> circleVerts;
    for (U32 i = 0; i < segments; i++) {
        F32 theta = 2.0f * 3.1415926f * (F32(i) / F32(segments));
        circleVerts.push_back({{ cx + radius * cosf(theta), cy + radius * sinf(theta), 0.0f }, {0,0}});
    }

    mFlatShader.use();
    mFlatShader.setVec4("uColor", color);
    mFlatShader.setMat4("projection", mOrtho);

    if (mActiveCamera) {
        mFlatShader.setMat4("view", mActiveCamera->getViewMatrix());
    } else {
        // Identity Matrix for view if no camera is active
        float identityView[16] = {
            1,0,0,0,
            0,1,0,0,
            0,0,1,0,
            0,0,0,1
        };
        mFlatShader.setMat4("view", identityView);
    }

    // Identity Matrix for model: vertices are already in screen coordinates
    float identityModel[16] = {
        1,0,0,0,
        0,1,0,0,
        0,0,1,0,
        0,0,0,1
    };
    mFlatShader.setMat4("model", identityModel);

    mLineMesh.updateDynamic(circleVerts.data(), (U32)circleVerts.size());

    glBindVertexArray(mLineMesh.getVAO());
    glDrawArrays(GL_LINE_LOOP, 0, (GLsizei)segments);
}
//-------------------------------------------------------------------------------
void CobraRender2D::updateOrto(S32 width, S32 height)
{

    if (!mActiveCamera && !mDefaultCamera)
    {
        mDefaultCamera = new CobraCamera(width, height);
        mActiveCamera = mDefaultCamera;
    } else {
        if (mActiveCamera)
            mActiveCamera->onResize(width, height);
        else {
            //mhhh bad situation where is my camera ?
        }

    }

    createOrthoMatrix(0.0f, width, height, 0.0f, -100.0f, 100.0f, mOrtho);
}
//-------------------------------------------------------------------------------
bool CobraRender2D::uglyDraw2DStretch (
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
    const Color4F& lColor   //= { 1.0f, 1.0f, 1.0f, 1.0f }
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
void CobraRender2D::beginFrame() //CobraCamera* cam)
{
    if (! mActiveCamera )
    {
        // log is to heavy here an assert ?
        // assert()
        return ;
    }



    // Bind the shader once
    mDefaultShader.use();
    mDefaultShader.setMat4("projection", mOrtho);

    if (mActiveCamera) {
        // We only upload the View matrix ONCE here
        mDefaultShader.setMat4("view", mActiveCamera->getViewMatrix());
    } else {
        float identity[16] = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
        mDefaultShader.setMat4("view", identity);
    }
}
//-------------------------------------------------------------------------------
bool CobraRender2D::draw2D(const DrawParams2D& dp) {
    if (!dp.image || !dp.image->getHandle() || mShaderFailed) return false;

    mDefaultShader.use();

    // Set Uniforms via our new helper methods
    mDefaultShader.setMat4("projection", mOrtho);

    float model[16];
    calculateModelMatrix(dp.x, dp.y, -dp.z, dp.rot, dp.w, dp.h, model);
    mDefaultShader.setMat4("model", model);

    mDefaultShader.setVec2("uFlip", dp.flipX ? -1.f : 1.f, dp.flipY ? -1.f : 1.f);
    mDefaultShader.setFloat("uTime", (dp.horizontalScrollSpeed != 0.f) ? (getGameTime() * dp.horizontalScrollSpeed) : 0.0f);
    mDefaultShader.setVec4("uTint", dp.color);
    mDefaultShader.setFloat("uAlphaThreshold", dp.alpha);

    // Texture Logic
    Point2F lTexPos, lTexSize;
    dp.image->getTextureRectById(dp.imgId, lTexPos, lTexSize);
    mDefaultShader.setVec2("uTexOffset", lTexPos.x, lTexPos.y);
    mDefaultShader.setVec2("uTexSize", lTexSize.x, lTexSize.y);

    // always blend!
    // if (dp.doBlend)
    //     glEnable(GL_BLEND);
    // else
    //     glDisable(GL_BLEND);


    glBindTexture(GL_TEXTURE_2D, dp.image->getHandle());
    mQuadMesh.draw();

    return true;
}

// bool CobraRender2D::draw2D(const DrawParams2D& dp)
// {
//
//     if (!dp.image || !dp.image->getHandle() || mShaderFailed ) {
//         //Log("invalid image or image handle!");
//         return false;
//     }
//
//     glUseProgram(mDefaultShaderProgram);
//     //update the projection
//     glUniformMatrix4fv(mProjLoc, 1, GL_FALSE, mOrtho);
//
//     // update the model
//     float model[16];
//
//     glUniform2f(mFlipLoc, dp.flipX ? -1.f : 1.f, dp.flipY ? -1.f : 1.f);
//
//     if ( dp.horizontalScrollSpeed != 0.f )
//     {
//         float totalOffset = getGameTime() * dp.horizontalScrollSpeed;
//         // Send the offset to the shader
//         glUniform1f(mTimeLoc, totalOffset);
//     } else {
//         glUniform1f(mTimeLoc, 0.f);
//     }
//
//     calculateModelMatrix(dp.x, dp.y, -dp.z, dp.rot, dp.w, dp.h, model);
//     glUniformMatrix4fv(mModelLoc, 1, GL_FALSE, model);
//
//     glDisable(GL_CULL_FACE); // Safety first!
//
//     if ( dp.doBlend )
//     {
//         glEnable(GL_BLEND);
//         glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//     }
//     glUniform4f(mTintLoc, dp.color.r, dp.color.g, dp.color.b, dp.color.a);
//
//
//     if (dp.alpha > 0.0f) {
//         glUniform1f(mAlphaLoc, dp.alpha);
//     }
//
//     // setup texture position and size by imageID (lImgId)
//     Point2F lTexPosition, lTexSize;
//     dp.image->getTextureRectById( dp.imgId, lTexPosition, lTexSize );
//     glUniform2f(mTexOffsetLoc, lTexPosition.x, lTexPosition.y);
//     glUniform2f(mTexSizeLoc, lTexSize.x, lTexSize.y ); // Pass the width/height of the tile in UV space
//
//
//     glBindVertexArray(mVAO); // Binds the recipe
//     glBindTexture(GL_TEXTURE_2D, dp.image->getHandle());
//     glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
//
//
//     if (dp.doBlend)
//         glDisable(GL_BLEND);
//
//     glUseProgram(0); //unload again ...
//
//     return true;
// }
