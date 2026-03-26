#pragma once
#include "glm/glm.hpp"
#include "glm/gtx/quaternion.hpp"
class Camera {
    public:
        glm::vec3 Position;
        glm::quat Rotation;
        
    private:
        float _aspect;
        float _near;
        float _far;

}; 