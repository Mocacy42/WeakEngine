#include "Render/Texture.h"

void Texture::LoadTexture(const char * path)
{
    stbi_set_flip_vertically_on_load(true);
    unsigned char * data = stbi_load(path,&_width, & _height,&_channel,0);
    if(data == nullptr)
    {
        std::cout<< "stbi load \" " << path << "\" failed \n";
        return ; 
    }
    
    GLenum format;
    if(_channel == 1) format = GL_RED;
    if(_channel == 3) format = GL_RGB;
    if(_channel == 4) format = GL_RGBA;

    glGenTextures(1, &_id);
    glBindTexture(GL_TEXTURE_2D , _id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, format, _width, _height, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(data);
}