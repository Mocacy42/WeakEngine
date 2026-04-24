#include "Render/Camera.h"

glm::mat4 Camera::GetViewMat()
{
    glm::mat4 rotationMatrix = glm::mat4_cast(Rotation);
    glm::mat4 view = glm::translate(glm::mat4(1.0f), -Position) * rotationMatrix;
    return view;
}
glm::mat4 Camera::GetProjectionMat()
{
    return glm::perspective(glm::radians(Fov), Aspect, Near, Far);
}