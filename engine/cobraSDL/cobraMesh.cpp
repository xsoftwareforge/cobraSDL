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
#include "cobraGL.h"
#include "cobraMesh.h"
//-------------------------------------------------------------------------------
CobraMesh::CobraMesh() : mVAO(0), mVBO(0), mEBO(0), mIndexCount(0)
{
}

CobraMesh::~CobraMesh()
{
    unload();
}
//-------------------------------------------------------------------------------
void CobraMesh::unload()
{
    if (mVAO != 0) {
        glDeleteVertexArrays(1, &mVAO);
        mVAO = 0;
    }
    if (mVBO != 0) {
        glDeleteBuffers(1, &mVBO);
        mVBO = 0;
    }
    if (mEBO != 0) {
        glDeleteBuffers(1, &mEBO);
        mEBO = 0;
    }
    mIndexCount = 0;
}
//-------------------------------------------------------------------------------
void CobraMesh::createStatic(Vertex* vertices, U32 vCount, U32* indices, U32 iCount)
{
    mIndexCount = iCount;

    glGenVertexArrays(1, &mVAO);
    glGenBuffers(1, &mVBO);
    glGenBuffers(1, &mEBO);

    glBindVertexArray(mVAO);

    // Upload Vertex Data
    glBindBuffer(GL_ARRAY_BUFFER, mVBO);
    glBufferData(GL_ARRAY_BUFFER, vCount * sizeof(Vertex), vertices, GL_STATIC_DRAW);

    // Upload Index Data
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, iCount * sizeof(U32), indices, GL_STATIC_DRAW);

    // Attribute 0: Position (F32 position[3])
    // The offset is 0
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);

    // Attribute 1: TexCoord (F32 texCoord[2])
    // The offset is the size of the position array (3 * 4 bytes = 12 bytes)
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(3 * sizeof(F32)));

    glBindVertexArray(0);
}
//-------------------------------------------------------------------------------
void CobraMesh::createEmpty()
{
    glGenVertexArrays(1, &mVAO);
    glGenBuffers(1, &mVBO);
    // No EBO needed for glDrawArrays (Lines/Circles)

    glBindVertexArray(mVAO);
    glBindBuffer(GL_ARRAY_BUFFER, mVBO);

    // Set up the same attributes as createStatic
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(3 * sizeof(F32)));

    glBindVertexArray(0);
}

//-------------------------------------------------------------------------------
void CobraMesh::updateDynamic(Vertex* vertices, U32 vCount, GLenum usage) {
    if (mVAO == 0) return;
    glBindBuffer(GL_ARRAY_BUFFER, mVBO);
    // Use glBufferSubData or glBufferData to update the GPU memory
    glBufferData(GL_ARRAY_BUFFER, vCount * sizeof(Vertex), vertices, usage);
}
//-------------------------------------------------------------------------------
void CobraMesh::draw()
{
    if (mVAO != 0) {
        glBindVertexArray(mVAO);
        glDrawElements(GL_TRIANGLES, mIndexCount, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
    }
}
