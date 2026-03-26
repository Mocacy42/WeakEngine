#pragma once
#include "glm/glm.hpp"
#include "Render/Material.h"
#include <vector>
struct Vertex
{
    glm::vec3 Position;
    glm::vec3 Normal;
    glm::vec4 Texcrood;
    glm::vec3 Tangent;
    glm::vec3 Bitangent;
};
class Mesh {
    public:

    private:
        std::vector<Vertex> _vertices;
        std::vector<unsigned int> _indices;
        std::shared_ptr<Material> _mainMat;
        
        unsigned int VAO;
        Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices) 
        {
            this->_vertices = vertices;
            this->_indices = indices;
            
         }

};