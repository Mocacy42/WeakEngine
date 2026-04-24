#version 330 core
in vec3 ourColor;
in vec2 uv;
out vec4 FragColor;

// 对应 C++ 中的 SetColor("uColor", ...) 和 SetFloat("uShininess", ...)
uniform vec3 uColor;
uniform float uShininess;
uniform sampler2D uTexture;

void main() {
    // 简单混合：顶点颜色 * 材质颜色
    vec4 col = texture(uTexture, uv);
    FragColor = vec4(1,1 ,1, 1.0) * col;
    
    // uShininess 可以在这里用于光照计算
}