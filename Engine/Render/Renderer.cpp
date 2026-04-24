#include "Render/Renderer.h"

void Renderer::Render()
{
    if(_material == nullptr || _mesh == nullptr)
    {
        std::cout << "mesh or materail is null" << std::endl;
        return;
    }
    
    _mesh->SetUp();
    _material->Use();
    _mesh->Draw();
}