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
#ifndef _COBRAMESH_H_
#define _COBRAMESH_H_

#include "cobraGL.h"
#include "cobraglobals.h"

/**
 * @class CobraMesh
 * @brief Manages OpenGL Vertex Array Objects (VAO) and Buffer Objects (VBO/EBO).
 *
 * This class encapsulates the GPU resources required to render geometry
 * using the global 'Vertex' structure defined in cobraglobals.h.
 */
class CobraMesh {
public:
    CobraMesh();
    ~CobraMesh();

    // Disable copy constructor and assignment operator to prevent
    // accidental duplication of GPU handles.
    CobraMesh(const CobraMesh&) = delete;

    void operator=(const CobraMesh&) = delete;

    void createStatic(Vertex2D* vertices, U32 vCount, U32* indices, U32 iCount);

    void updateDynamic(Vertex2D* vertices, U32 vCount); //, GLenum usage = GL_DYNAMIC_DRAW);

    void draw(U32 count = 0, bool useIndices = true, GLenum mode = GL_TRIANGLES);


    void unload();

    // Initializer for dynamic meshes (creates handles without data)
    // void createEmpty();
    void createEmpty(U32 maxVertices);

    // Getter for the VAO handle
    GLuint getVAO() const { return mVAO; }
    GLuint getVBO() const { return mVBO; }
    GLuint getEBO() const { return mEBO; }

private:
    GLuint mVAO;         ///< Handle for the Vertex Array Object.
    GLuint mVBO;         ///< Handle for the Vertex Buffer Object (Vertex data).
    GLuint mEBO;         ///< Handle for the Element Buffer Object (Index data).
    U32    mIndexCount;  ///< Number of indices to draw.
    U32    mMaxVertices; ///< maxVertices guessed or known for the VBO
};

#endif
