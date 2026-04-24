#pragma once
#include "glm/glm.hpp"
#include "Render/Material.h"
#include <vector>
struct Vertex
{
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec3 Tangent;
    glm::vec3 Bitangent;
    glm::vec4 Color;
    glm::vec2 Texcoord0;
    glm::vec2 Texcoord1;
    glm::vec2 Texcoord2;
    glm::vec2 Texcoord3;
    glm::vec2 Texcoord4;
    glm::vec2 Texcoord5;
    glm::vec2 Texcoord6;
    glm::vec2 Texcoord7;
    glm::vec2 Texcoord8;
};
class Mesh {
    public:
    void SetUp();
    void Draw();
    Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices) 
    {
        this->_vertices = vertices;
        this->_indices = indices;    
    }
    private:
        std::vector<Vertex> _vertices;
        std::vector<unsigned int> _indices;
        std::shared_ptr<Material> _mainMat;
        unsigned int VAO, VBO, EBO;
        

};