#include "Core/GLFWInputSystem.h"

KeyCode GLFWInputSystem::ConvertFromKey (int originalKey) const 
{
    if (originalKey < 0 || originalKey >= static_cast<int>(s_glfwToEngineMap.size())) 
    {
        return KeyCode::Unknown;
    }
    return s_glfwToEngineMap[originalKey];
}
void GLFWInputSystem::Update() 
{
    _currKeys.reset();
    for(int i =0; i <= GLFW_KEY_LAST; ++i)
    {
        int state = glfwGetKey(_window , i);
        if(state == GLFW_PRESS || state == GLFW_REPEAT)
        {
            KeyCode key = ConvertFromKey(i);
            if (key != KeyCode::Unknown) {
                _currKeys.set(static_cast<size_t>(key));
            }
        }
    }
    _deltaMouseX = _currMouseX - _prevMouseX;
    _deltaMouseY = _currMouseY - _prevMouseY;
    _deltaScrollX = _currScrollX - _prevScrollX;
    _deltaScrollY = _currScrollY - _prevScrollY;
    
    _prevKeys = _currKeys;
    _prevScrollX = _currScrollX;
    _prevScrollY = _currScrollY;
    _prevMouseX = _currMouseX;
    _prevMouseY = _currMouseY;
    
}

bool GLFWInputSystem::GetKeyDown(KeyCode keyCode) const 
{
    auto key = static_cast<int>(keyCode);
    if(key < 0 || key >= 512) return false;
    return _currKeys[key];
}
bool GLFWInputSystem::GetKeyPressed(KeyCode keyCode) const  
{
    auto key = static_cast<int>(keyCode);
    if(key <0 || key >= 512) return false;
    return _currKeys[key] && !_prevKeys[key];
}
bool GLFWInputSystem::GetKeyReleased(KeyCode keyCode) const 
{
    auto key = static_cast<int>(keyCode);
    if(key <0 || key >= 512) return false;
    return !_currKeys[key] && _prevKeys[key];
}

glm::vec2 GLFWInputSystem::GetScroll() const {return glm::vec2(_deltaScrollX,_deltaScrollY);};
glm::vec2 GLFWInputSystem::GetMousePos() const {return glm::vec2(_currMouseX,_currMouseY);};
glm::vec2 GLFWInputSystem::GetDeltaMouse()const {return glm::vec2(_deltaMouseX,_deltaMouseY);};