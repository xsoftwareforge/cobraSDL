//-----------------------------------------------------------------------------
// Simple math helper for cobraSDL (column-major Mat4)
//-----------------------------------------------------------------------------
#ifndef _COBRAMATH_H_
#define _COBRAMATH_H_

#include "cobraglobals.h"
#include <string.h>
#include <math.h>

struct Mat4
{
    float m[16];
};

inline Mat4 Mat4Identity()
{
    Mat4 r;
    memset(r.m, 0, sizeof(r.m));
    r.m[0]  = 1.f;
    r.m[5]  = 1.f;
    r.m[10] = 1.f;
    r.m[15] = 1.f;
    return r;
}

inline Mat4 Mat4Ortho(float left, float right, float bottom, float top, float znear, float zfar)
{
    Mat4 r = Mat4Identity();
    r.m[0]  = 2.f / (right - left);
    r.m[5]  = 2.f / (top - bottom);
    r.m[10] = -2.f / (zfar - znear);
    r.m[12] = - (right + left) / (right - left);
    r.m[13] = - (top + bottom) / (top - bottom);
    r.m[14] = - (zfar + znear) / (zfar - znear);
    return r;
}

inline Mat4 Mat4Mul(const Mat4& a, const Mat4& b)
{
    Mat4 r;
    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col) {
            r.m[col + row * 4] =
                a.m[0 + row * 4] * b.m[col + 0] +
                a.m[1 + row * 4] * b.m[col + 4] +
                a.m[2 + row * 4] * b.m[col + 8] +
                a.m[3 + row * 4] * b.m[col + 12];
        }
    }
    return r;
}

inline Mat4 Mat4Translate(float x, float y, float z)
{
    Mat4 r = Mat4Identity();
    r.m[12] = x;
    r.m[13] = y;
    r.m[14] = z;
    return r;
}

inline Mat4 Mat4Scale(float sx, float sy, float sz)
{
    Mat4 r = Mat4Identity();
    r.m[0]  = sx;
    r.m[5]  = sy;
    r.m[10] = sz;
    return r;
}

inline Mat4 Mat4RotateZ(float radians)
{
    Mat4 r = Mat4Identity();
    float c = cosf(radians);
    float s = sinf(radians);
    r.m[0] = c;  r.m[4] = -s;
    r.m[1] = s;  r.m[5] =  c;
    return r;
}

#endif //_COBRAMATH_H_
