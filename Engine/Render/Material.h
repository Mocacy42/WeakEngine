#pragma once
#include "Render/Shader.h"
#include "string"
#include <map>
#include <memory>
#include "Render/Texture.h"
union ParameterVal
{
    float fval;
    int ival;
    bool bval;
    glm::vec2 float2;
    glm::vec3 float3;
    glm::vec4 float4;
    glm::mat2 matrix2;
    glm::mat3 matrix3;
    glm::mat4 matrix4;
    int textureIndex; // texture id
};
enum UniformType { U_INT, U_FLOAT, U_BOOL, U_VEC2, U_VEC3, U_VEC4, U_MAT2, U_MAT3, U_MAT4, U_TEXTURE};

struct UniformData
{
    UniformType typeEnum;
    ParameterVal val;
    std::string name;
    bool isdirty;
};

class Material {
    public:
        Material(){}
        Material(std::shared_ptr<Shader> s) : _shader(s){}
        ~Material(){}

        inline void SetShader(std::shared_ptr<Shader> s){_shader = s;}
        inline void SetFloat(const std::string & key,float val)
        {
            _materialBolck[key] = {UniformType::U_FLOAT, val, key , true};
        }
        inline void SetBool(const std::string & key,bool val)
        {
            UniformData data;
            data.name = key;
            data.typeEnum = UniformType::U_BOOL;
            data.val.bval = val;
            data.isdirty = true;
            _materialBolck[key] = data;
        }

        inline void SetInt(const std::string & key,int val)
        {
            UniformData data;
            data.name = key;
            data.typeEnum = UniformType::U_INT;
            data.val.ival = val;
            data.isdirty = true;
            _materialBolck[key] = data;
        }

        inline void SetTexture(const std::string & key, std::shared_ptr<Texture> tex)
        {
            _textures[key] = tex;
            UniformData data;
            data.name = key;
            data.typeEnum = UniformType::U_TEXTURE;
            data.val.textureIndex = tex->GetID();
            data.isdirty = true;
            _materialBolck[key] = data;
        }

        inline void SetVec2(const std::string & key,glm::vec2 val)
        {
            UniformData data;
            data.name = key;
            data.typeEnum = UniformType::U_VEC2;
            data.val.float2 = val;
            data.isdirty = true;
            _materialBolck[key] = data;
        }

        inline void SetVec3(const std::string & key,glm::vec3 val)
        {
            UniformData data;
            data.name = key;
            data.typeEnum = UniformType::U_VEC3;
            data.val.float3 = val;
            data.isdirty = true;
            _materialBolck[key] = data;
        }
        inline void SetVec4(const std::string & key,glm::vec4 val)
        {
            UniformData data;
            data.name = key;
            data.typeEnum = UniformType::U_VEC4;
            data.val.float4 = val;
            data.isdirty = true;
            _materialBolck[key] = data;
        }
        inline void SetMat2(const std::string & key,glm::mat2 val)
        {
            UniformData data;
            data.name = key;
            data.typeEnum = UniformType::U_MAT2;
            data.val.matrix2 = val;
            data.isdirty = true;
            _materialBolck[key] = data;
        }
        inline void SetMat3(const std::string & key,glm::mat3 val)
        {
            UniformData data;
            data.name = key;
            data.typeEnum = UniformType::U_MAT3;
            data.val.matrix3 = val;
            data.isdirty = true;
            _materialBolck[key] = data;
        }
        inline void SetMat4(const std::string & key,glm::mat4 val)
        {
            UniformData data;
            data.name = key;
            data.typeEnum = UniformType::U_MAT4;
            data.val.matrix4 = val;
            data.isdirty = true;
            _materialBolck[key] = data;
        }
        
        inline void Use() {
        // 1. 激活 Shader
        _shader->Use();

        // 2. 遍历所有缓存的参数并发送给 GPU
        for (auto& pair : _materialBolck) {
            UniformData& data = pair.second;
            if(data.isdirty == false) continue;

            switch (data.typeEnum) {
                case U_BOOL:
                    _shader->SetBool(data.name, data.val.bval);
                    break;
                case U_INT:
                    _shader->SetInt(data.name, data.val.ival);
                    break;
                case U_FLOAT:
                    _shader->SetFloat(data.name, data.val.fval);
                    break;
                case U_VEC2:
                    _shader->SetVec2(data.name, data.val.float2);
                    break;   
                case U_VEC3:
                    _shader->SetVec3(data.name, data.val.float3);
                    break;
                case U_VEC4:
                    _shader->SetVec4(data.name, data.val.float4);
                    break;
                case U_MAT2:
                    _shader->SetMat2(data.name, data.val.matrix2);
                    break;
                case U_MAT3:
                    _shader->SetMat3(data.name, data.val.matrix3);
                    break;
                case U_MAT4:
                    _shader->SetMat4(data.name, data.val.matrix4);
                    break;
                case U_TEXTURE:
                    int unit = data.val.textureIndex;
                    auto it = _textures.find(data.name);
                    if(it != _textures.end())
                    {
                        glActiveTexture(GL_TEXTURE0 + unit);
                        it->second->Bind();
                        _shader->SetInt(data.name,unit);
                    }
                    break;
            }
            data.isdirty = true;
        }
    }


    private:
        std::shared_ptr<Shader>  _shader;
        std::map<std::string, UniformData> _materialBolck;
        std::unordered_map<std::string , std::shared_ptr<Texture>> _textures;
        
};