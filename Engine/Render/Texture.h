#pragma once
#include "glad/glad.h"
#include "ThirdParty/stb_image.h"
#include <iostream>

class Texture {
private:
    GLuint _id;
    int _width, _height,_channel;

public:
    Texture(){}
    ~Texture(){}
    Texture(const char * path) {LoadTexture(path);}
    void LoadTexture(const char * path);

    
    // 禁用拷贝构造，强制使用 shared_ptr 管理
    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;
    
    GLuint GetID() const {return _id;}
    void Bind() const { glBindTexture(GL_TEXTURE_2D, _id);}
};

