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


// support
std::string Shader::LoadShaderCode(const char* filePath)
{
    std::string code;
    std::ifstream file;

    // 1. 确保文件流在发生异常时抛出异常（可选，增强健壮性）
    file.exceptions(std::ifstream::failbit | std::ifstream::badbit);

    try
    {
        // 2. 打开文件
        file.open(filePath);
        
        // 3. 使用 stringstream 读取整个文件内容
        std::stringstream stream;
        stream << file.rdbuf(); // 将文件缓冲区的内容读入流
        file.close();

        // 4. 转换为字符串
        code = stream.str();
    }
    catch (std::ifstream::failure e)
    {
        // 5. 错误处理：文件无法读取
        std::cerr << "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ: " << filePath << std::endl;
    }

    return code;
}
void Shader::CheckCompileErrors(unsigned int shader, std::string type)
{
    int success;
    char infoLog[1024]; // 用于存储错误日志的缓冲区

    // 判断是检查“着色器”还是“程序”的编译/链接状态
    if (type != "PROGRAM")
    {
        // 检查单个着色器 (Vertex, Fragment, Geometry...)
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success)
        {
            glGetShaderInfoLog(shader, 1024, NULL, infoLog);
            std::cerr << "ERROR::SHADER_COMPILATION_ERROR of type: " << type << "\n" << infoLog << "\n -- --------------------------------------------------- -- " << std::endl;
        }
    }
    else
    {
        // 检查程序链接 (Linking)
        glGetProgramiv(shader, GL_LINK_STATUS, &success);
        if (!success)
        {
            glGetProgramInfoLog(shader, 1024, NULL, infoLog);
            std::cerr << "ERROR::PROGRAM_LINKING_ERROR of type: " << type << "\n" << infoLog << "\n -- --------------------------------------------------- -- " << std::endl;
        }
    }
}