#include "Shader.h"
#include "glm/gtc/type_ptr.hpp"
Shader::Shader(const char * vp, const char * fp)
{
    std::string vertexCode = LoadShaderCode(vp);
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    const char * vShaderCode = vertexCode.c_str();
    glShaderSource(vertexShader , 1, &vShaderCode, NULL);
    glCompileShader(vertexShader);
    CheckCompileErrors(vertexShader, "VERTEX");
    
    std::string fragmentCode = LoadShaderCode(fp);
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    const char * fShaderCode = fragmentCode.c_str();
    glShaderSource(fragmentShader , 1, &fShaderCode, NULL);
    glCompileShader(fragmentShader);
    CheckCompileErrors(fragmentShader, "FRAGMENT");

    _id = glCreateProgram();
    glAttachShader(_id, vertexShader);
    glAttachShader(_id, fragmentShader);
    glLinkProgram(_id);
    CheckCompileErrors(_id, "PROGRAM");

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    
}

void Shader::Use()
{
    glUseProgram(_id);
}
 void Shader::SetBool(const std::string &name, bool value) const {
    glUniform1i(glGetUniformLocation(_id, name.c_str()), (int)value);
}
void Shader::SetInt(const std::string &name, int value) const {
    glUniform1i(glGetUniformLocation(_id, name.c_str()), value);
}
void Shader::SetFloat(const std::string &name, float value) const {
    glUniform1f(glGetUniformLocation(_id, name.c_str()), value);
}
void Shader::SetVec2(const std::string &name, const glm::vec2 &value) const {
    glUniform2fv(glGetUniformLocation(_id, name.c_str()), 1, glm::value_ptr(value));  
}
void Shader::SetVec3(const std::string &name, const glm::vec3 &value) const {
    glUniform3fv(glGetUniformLocation(_id, name.c_str()), 1, glm::value_ptr(value));  
}
void Shader::SetVec4(const std::string &name, const glm::vec4 &value) const {
    glUniform4fv(glGetUniformLocation(_id, name.c_str()), 1, glm::value_ptr(value));  
}

void Shader::SetMat2(const std::string &name, const glm::mat2 &value) const {
    glUniformMatrix2fv(glGetUniformLocation(_id, name.c_str()), 1,GL_FALSE ,glm::value_ptr(value));  
}
void Shader::SetMat3(const std::string &name, const glm::mat3 &value) const {
    glUniformMatrix3fv(glGetUniformLocation(_id, name.c_str()), 1, GL_FALSE, glm::value_ptr(value));  
}
void Shader::SetMat4(const std::string &name, const glm::mat4 &mat) const {
    glUniformMatrix4fv(glGetUniformLocation(_id, name.c_str()), 1, GL_FALSE, glm::value_ptr(mat));
}
void Shader::SetTexture(const std::string & name,int value)const{
    glActiveTexture(GL_TEXTURE0 + value);
    glBindTexture(GL_TEXTURE_2D, value); // iVal 存的是纹理 ID
    glUniform1i(_id, value);
}