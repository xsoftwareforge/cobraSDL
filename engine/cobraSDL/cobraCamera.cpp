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
#include "cobraCamera.h"
#include <cstring>

CobraCamera::CobraCamera(F32 width, F32 height)
: mWidth(width), mHeight(height), mZoom(1.0f), mDirty(true)
{
    mPosition = { width * 0.5f, height * 0.5f };
    update();
}

void CobraCamera::update() {
    if (!mDirty) return;

    // Reset to Identity Matrix
    std::memset(mViewMatrix, 0, sizeof(mViewMatrix));

    mViewMatrix[0] = mZoom;  // Scale X
    mViewMatrix[5] = mZoom;  // Scale Y
    mViewMatrix[10] = 1.0f;  // Scale Z
    mViewMatrix[15] = 1.0f;  // W

    // Translation (Column-major order for OpenGL)
    // Formula: -pos * zoom + (screen_size / 2)
    mViewMatrix[12] = -mPosition.x * mZoom + (mWidth * 0.5f);
    mViewMatrix[13] = -mPosition.y * mZoom + (mHeight * 0.5f);

    mDirty = false;
}
