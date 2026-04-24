#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 4) in vec3 aColor;
layout (location = 5) in vec2 texcoord;

out vec3 ourColor;
out vec2 uv;

uniform mat4 uModel; // 对应 C++ 中的 SetMatrix("uModel", ...)
uniform mat4 uView;
uniform mat4 uProjection;

void main() {
    gl_Position = uProjection * uView * uModel * vec4(aPos, 1.0);
    uv = texcoord;
    ourColor = aColor;
}