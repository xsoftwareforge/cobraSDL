#pragma once
#ifndef _COBRASHADERSOURCES_H_
#define _COBRASHADERSOURCES_H_

#ifdef __EMSCRIPTEN__
#define GLSL_VERSION "#version 300 es\nprecision highp float;\n"
#else
#define GLSL_VERSION "#version 330 core\n"
#endif

// --- Default Sprite Shader ---

inline const char* vertexShaderSource = GLSL_VERSION R"(
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;

out vec2 TexCoord;

uniform mat4 model;
uniform mat4 view; //Camera
uniform mat4 projection;

void main() {
//    gl_Position = projection * model * vec4(aPos, 1.0);
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    TexCoord = aTexCoord;
}
)";

inline const char* fragmentShaderSource = GLSL_VERSION R"(
out vec4 FragColor;
in vec2 TexCoord;

uniform sampler2D ourTexture;
uniform vec4 uTint;
uniform float uAlphaThreshold;
uniform vec2 uTexOffset;
uniform vec2 uTexSize;
uniform vec2 uFlip;
uniform float uTime;

void main() {
    // Calculate final UV with tile offset and size
    vec2 finalUV = uTexOffset + (TexCoord * uTexSize);

    // Apply horizontal scrolling
    finalUV.x += uTime;

    // Apply UV Flip logic
    finalUV = mix(finalUV, 1.0 - finalUV, step(uFlip, vec2(0.0)));

    vec4 texColor = texture(ourTexture, finalUV);

    // Gamma Correction: sRGB to Linear
    texColor.rgb = pow(texColor.rgb, vec3(2.2));

    if (texColor.a <= uAlphaThreshold) {
        discard;
    }

    FragColor = texColor * uTint;
}
)";

// --- Flat Color Shader (for Primitives) ---
inline const char* flatVertexShaderSource = GLSL_VERSION R"(
layout (location = 0) in vec3 aPos;

uniform mat4 model;
uniform mat4 view; // Added for Camera support
uniform mat4 projection;

void main() {
    gl_Position = projection * view * model * vec4(aPos, 1.0);
}
)";


inline const char* flatFragmentShaderSource = GLSL_VERSION R"(
out vec4 FragColor;
uniform vec4 uColor;

void main() {
    FragColor = uColor;
}
)";

#endif
