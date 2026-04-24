#pragma once
#include "glm/glm.hpp"
#include "glm/gtc/quaternion.hpp"
#include "glm/gtc/matrix_transform.hpp"
class Camera {
    public:
        glm::vec3 Position;
        glm::quat Rotation;
        float Aspect;
        float Near;
        float Far;
        float Fov;

        glm::mat4 GetViewMat();
        glm::mat4 GetProjectionMat();
        
        Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f), 
           float aspect = 16.0f/9.0f, 
           float nearPlane = 0.1f, 
           float farPlane = 100.0f)
        : Position(position), 
          Rotation(glm::quat(1.0f, 0.0f, 0.0f, 0.0f)), // 初始化为单位四元数 (无旋转)
          Aspect(aspect), 
          Near(nearPlane), 
          Far(farPlane),
          Fov(45.0f) // 默认 45 度视野
        { }


}; 