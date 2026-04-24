#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>
#include <iostream>
#include <sstream>
#include <fstream>

class Shader
{
    public:
        unsigned int _id;
        Shader(const char * vertexPath, const char * fragmentPath);
        void Use();

        void SetBool(const std::string & key , bool value) const;
        void SetInt(const std::string & key , int value) const;
        void SetFloat(const std::string & key , float value) const;
        void SetVec2(const std::string & key ,const glm::vec2 & value)const;
        void SetVec3(const std::string & key ,const glm::vec3 & value)const;
        void SetVec4(const std::string & key ,const glm::vec4 & value)const;
        void SetMat2(const std::string & key ,const glm::mat2 & value)const;
        void SetMat3(const std::string & key ,const glm::mat3 & value)const;
        void SetMat4(const std::string & key ,const glm::mat4 & value)const;
        void SetTexture(const std::string & name,int value)const;
    private:
        void CheckCompileErrors(unsigned int shader, std::string type);
        std::string LoadShaderCode(const char * filePath);
};