

static const char* kVertexShaderSrc = R"GLSL(
#version 460 core
layout(location = 0) in vec2  aPos;        // local quad coords (0..1)
layout(location = 1) in ivec2 aGridCoord;  // per-instance grid (x,y)
layout(location = 2) in vec4 uColor; 

out vec4 vColor;

uniform mat4 uProj;     // orthographic projection
uniform float uSize;    // square size in pixels
uniform vec2 uOrigin;   // pixel origin (top-left)

void main() {
    vec2 offset_px = uOrigin + vec2(aGridCoord) * uSize;
    vec2 world     = offset_px + aPos * uSize;
    gl_Position    = uProj * vec4(world, 0.0, 1.0);
}

)GLSL";
