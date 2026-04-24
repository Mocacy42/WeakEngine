#pragma once
#include "Mesh.h"
#include "Material.h"
#include <memory>
class Renderer
{
    public:
    void Render();
    inline void SetMesh(std::shared_ptr<Mesh> mesh) {_mesh = mesh;}
    inline void SetMaterial(std::shared_ptr<Material> material) {_material = material;}

    private:
    std::shared_ptr<Mesh> _mesh;
    std::shared_ptr<Material> _material;
};