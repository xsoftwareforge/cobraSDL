//-----------------------------------------------------------------------------
// Copyright (c) 2025 Ohmtal Game Studio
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
#pragma once
#include "cobraglobals.h"

class CobraCamera {
public:
    CobraCamera(F32 width, F32 height);

    // Transformation methods
    void setPosition(const Point2F& pos) { mPosition = pos; mDirty = true; }
    void move(const Point2F& delta)      { mPosition.x += delta.x; mPosition.y += delta.y; mDirty = true; }
    void setZoom(F32 zoom)               { mZoom = (zoom > 0.01f) ? zoom : 0.01f; mDirty = true; }
    void moveZoom( F32 delta )           { setZoom(mZoom + delta);}
    void onResize(F32 newWidth, F32 newHeight) { mWidth = newWidth; mHeight = newHeight; mDirty = true; }
    // Update and Access
    void update();
    const float* getViewMatrix() const { return mViewMatrix; }

    // Utility: Center camera on a target
    void lookAt(F32 x, F32 y) { setPosition({x, y}); }

    Point2F getPosition() const { return mPosition; }
    F32     getZoom() const { return mZoom; }

    Point2F getSize() const { return { mWidth, mHeight }; }

private:
    F32 mWidth;
    F32 mHeight;
    F32 mZoom;
    bool mDirty;
    Point2F mPosition;
    alignas(16) float mViewMatrix[16];

};
