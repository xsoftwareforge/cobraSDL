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
#include "cobraShader.h"

#include "cobraGL.h"
#include "errorlog.h"

//-------------------------------------------------------------------------------
bool CobraShader::load(const char* vSource, const char* fSource)
{
    GLuint sVertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(sVertex, 1, &vSource, nullptr);
    glCompileShader(sVertex);
    if (!checkCompileErrors(sVertex, "VERTEX")) return false;

    GLuint sFragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(sFragment, 1, &fSource, nullptr);
    glCompileShader(sFragment);
    if (!checkCompileErrors(sFragment, "FRAGMENT")) return false;

    mProgram = glCreateProgram();
    glAttachShader(mProgram, sVertex);
    glAttachShader(mProgram, sFragment);
    glLinkProgram(mProgram);

    bool linked = checkCompileErrors(mProgram, "PROGRAM");

    glDeleteShader(sVertex);
    glDeleteShader(sFragment);
    return linked;
}
//-------------------------------------------------------------------------------
void CobraShader::use()
{
    if (mProgram) glUseProgram(mProgram);
}
//-------------------------------------------------------------------------------
void CobraShader::unload()
{
    if (mProgram) {
        glDeleteProgram(mProgram);
        mProgram = 0;
    }
    mUniformLocs.clear();
}
//-------------------------------------------------------------------------------
GLint CobraShader::getLoc(const std::string& name)
{
    if (mUniformLocs.count(name)) return mUniformLocs[name];
    GLint loc = glGetUniformLocation(mProgram, name.c_str());
    mUniformLocs[name] = loc;
    return loc;
}
//-------------------------------------------------------------------------------
void CobraShader::setMat4(const std::string& name, const float* matrix)
{
    glUniformMatrix4fv(getLoc(name), 1, GL_FALSE, matrix);
}
//-------------------------------------------------------------------------------
void CobraShader::setVec4(const std::string& name, const Color4F& color)
{
    glUniform4f(getLoc(name), color.r, color.g, color.b, color.a);
}
//-------------------------------------------------------------------------------
void CobraShader::setVec2(const std::string& name, float x, float y)
{
    glUniform2f(getLoc(name), x, y);
}
//-------------------------------------------------------------------------------
void CobraShader::setFloat(const std::string& name, float value)
{
    glUniform1f(getLoc(name), value);
}
//-------------------------------------------------------------------------------
bool CobraShader::checkCompileErrors(GLuint shader, std::string type)
{
    GLint success;
    GLchar infoLog[1024];
    if (type != "PROGRAM") {
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(shader, 1024, nullptr, infoLog);
            Log("SHADER_COMPILATION_ERROR of type: %s\n%s", type.c_str(), infoLog);
        }
    } else {
        glGetProgramiv(shader, GL_LINK_STATUS, &success);
        if (!success) {
            glGetProgramInfoLog(shader, 1024, nullptr, infoLog);
            Log("PROGRAM_LINKING_ERROR of type: %s\n%s", type.c_str(), infoLog);
        }
    }
    return success;
}
