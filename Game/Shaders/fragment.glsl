#version 330 core
in vec3 ourColor;
out vec4 FragColor;

// 对应 C++ 中的 SetColor("uColor", ...) 和 SetFloat("uShininess", ...)
uniform vec3 uColor;
uniform float uShininess;

void main() {
    // 简单混合：顶点颜色 * 材质颜色
    FragColor = vec4(ourColor * uColor, 1.0);
    
    // uShininess 可以在这里用于光照计算
}