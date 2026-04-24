#pragma once
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <vector>
#include <string>
#include <iostream>
#include <memory>
#include "Render/Mesh.h"
#include "Render/Material.h"
#include "Render/Renderer.h"
class Model
{
    public:
        Model();
        ~Model();

        void LoadModel(const char * path);
        
    private:
        std::vector<Mesh> _meshes;
        std::vector<Material> _material;
        std::vector<Renderer> _renderer;
        std::string _modelPath;
        void ProcessNode(aiNode * node ,const aiScene * scene);
        Mesh ProcessAiMesh(aiMesh * aimesh, const aiScene * scene);
        Material ProcessAiMaterial(aiMaterial * aimat, const aiScene * scene);
        inline glm::mat4 aiMatrix4x4ToGlm(const aiMatrix4x4* from) {
            glm::mat4 to;
            // 读取矩阵数据
            to[0][0] = from->a1; to[0][1] = from->a2; to[0][2] = from->a3; to[0][3] = from->a4;
            to[1][0] = from->b1; to[1][1] = from->b2; to[1][2] = from->b3; to[1][3] = from->b4;
            to[2][0] = from->c1; to[2][1] = from->c2; to[2][2] = from->c3; to[2][3] = from->c4;
            to[3][0] = from->d1; to[3][1] = from->d2; to[3][2] = from->d3; to[3][3] = from->d4;
            return to;
        }

        inline glm::vec3 aiVector3DToGlm(const aiVector3D & aiVec3)
        {
            return glm::vec3(aiVec3.x, aiVec3.y, aiVec3.z);
        }
        inline glm::vec4 aiColor4DToGlm(const aiColor4D & aiVec4)
        {
            return glm::vec4(aiVec4.r, aiVec4.g, aiVec4.b, aiVec4.a);
        }
    };