#pragma once
#include "glad/glad.h"
class Texture {
private:
    GLuint _id;
    int _width, _height;
    // ...

public:
// 构造：加载图片，生成 _ID
Texture(const char* path) {
    glGenTextures(1, &_id);
    
    // // ... stbi_load, glBindTexture, glTexImage2D, 设置参数 ...
    // if (!/*加载成功*/) {
        //     // 如果失败，RAII 确保部分生成的 _id 也能被清理（虽然通常 glGen 后没绑定前删了也没事）
        //     throw std::runtime_error("Failed to load texture");
        // }
    }
    ~Texture() {
        if (_id != 0) {
            glDeleteTextures(1, &_id);
            _id = 0; 
        }
    }
    
    // 禁用拷贝构造，强制使用 shared_ptr 管理
    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;
    
    GLuint GetID() const {return _id;}
    void Bind() const { glBindTexture(GL_TEXTURE_2D, _id);}
};