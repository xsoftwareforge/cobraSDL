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
#ifndef _COBRASHADER_H_
#define _COBRASHADER_H_

#include "cobraGL.h"
#include "cobraglobals.h"
#include <unordered_map>
#include <string>

class CobraShader {
public:
    CobraShader() : mProgram(0) {}
    ~CobraShader() { unload(); }

    bool load(const char* vSource, const char* fSource);
    void use();
    void unload();

    // Setters for Uniforms (C++17 optimized)
    void setMat4(const std::string& name, const float* matrix);
    void setVec4(const std::string& name, const Color4F& color);
    void setVec2(const std::string& name, float x, float y);
    void setFloat(const std::string& name, float value);

private:
    GLuint mProgram;
    std::unordered_map<std::string, GLint> mUniformLocs;

    GLint getLoc(const std::string& name);
    bool checkCompileErrors(GLuint shader, std::string type);
};

#endif
