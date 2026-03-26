#pragma once
#include "Core/InputDef.h"
#include <glm/glm.hpp>

class IInputSystem {
    public:
    virtual ~IInputSystem() = default;

    /// @brief update middle mouse axis
    virtual void Update() = 0;
    
    virtual KeyCode ConvertFromKey (int originalKey) const = 0;
    virtual bool GetKeyDown(KeyCode key) const = 0;
    virtual bool GetKeyPressed(KeyCode key) const = 0;
    virtual bool GetKeyReleased(KeyCode key) const = 0;

    virtual glm::vec2 GetScroll() const = 0;
    virtual glm::vec2 GetMousePos() const = 0;
    virtual glm::vec2 GetDeltaMouse()const =  0;
};