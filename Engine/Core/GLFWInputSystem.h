#pragma once
#include "Core/IInputSystem.h"
#include <GLFW/glfw3.h>
#include <bitset>
#include <array>

#define MAP_KEY(glfw_key, engine_key) { glfw_key, static_cast<int>(KeyCode::engine_key) }
static const std::array<KeyCode, 512> s_glfwToEngineMap = []() {
    std::array<KeyCode, 512> map{};
    
    // 初始化为 Unknown
    map.fill(KeyCode::Unknown);

    // --- 字母键 ---
    // 注意：GLFW_KEY_A 的值通常是 65，但我们不硬编码 65，直接用宏
    map[GLFW_KEY_A] = KeyCode::A;
    map[GLFW_KEY_B] = KeyCode::B;
    map[GLFW_KEY_C] = KeyCode::C;
    map[GLFW_KEY_D] = KeyCode::D;
    map[GLFW_KEY_E] = KeyCode::E;
    map[GLFW_KEY_F] = KeyCode::F;
    map[GLFW_KEY_G] = KeyCode::G;
    map[GLFW_KEY_H] = KeyCode::H;
    map[GLFW_KEY_I] = KeyCode::I;
    map[GLFW_KEY_J] = KeyCode::J;
    map[GLFW_KEY_K] = KeyCode::K;
    map[GLFW_KEY_L] = KeyCode::L;
    map[GLFW_KEY_M] = KeyCode::M;
    map[GLFW_KEY_N] = KeyCode::N;
    map[GLFW_KEY_O] = KeyCode::O;
    map[GLFW_KEY_P] = KeyCode::P;
    map[GLFW_KEY_Q] = KeyCode::Q;
    map[GLFW_KEY_R] = KeyCode::R;
    map[GLFW_KEY_S] = KeyCode::S;
    map[GLFW_KEY_T] = KeyCode::T;
    map[GLFW_KEY_U] = KeyCode::U;
    map[GLFW_KEY_V] = KeyCode::V;
    map[GLFW_KEY_W] = KeyCode::W;
    map[GLFW_KEY_X] = KeyCode::X;
    map[GLFW_KEY_Y] = KeyCode::Y;
    map[GLFW_KEY_Z] = KeyCode::Z;

    // --- 数字键 ---
    map[GLFW_KEY_0] = KeyCode::D0;
    map[GLFW_KEY_1] = KeyCode::D1;
    map[GLFW_KEY_2] = KeyCode::D2;
    map[GLFW_KEY_3] = KeyCode::D3;
    map[GLFW_KEY_4] = KeyCode::D4;
    map[GLFW_KEY_5] = KeyCode::D5;
    map[GLFW_KEY_6] = KeyCode::D6;
    map[GLFW_KEY_7] = KeyCode::D7;
    map[GLFW_KEY_8] = KeyCode::D8;
    map[GLFW_KEY_9] = KeyCode::D9;

    // --- 功能键 ---
    map[GLFW_KEY_F1] = KeyCode::F1;
    map[GLFW_KEY_F2] = KeyCode::F2;
    map[GLFW_KEY_F3] = KeyCode::F3;
    map[GLFW_KEY_F4] = KeyCode::F4;
    map[GLFW_KEY_F5] = KeyCode::F5;
    map[GLFW_KEY_F6] = KeyCode::F6;
    map[GLFW_KEY_F7] = KeyCode::F7;
    map[GLFW_KEY_F8] = KeyCode::F8;
    map[GLFW_KEY_F9] = KeyCode::F9;
    map[GLFW_KEY_F10] = KeyCode::F10;
    map[GLFW_KEY_F11] = KeyCode::F11;
    map[GLFW_KEY_F12] = KeyCode::F12;

    // --- 控制键 ---
    map[GLFW_KEY_SPACE] = KeyCode::Space;
    map[GLFW_KEY_ENTER] = KeyCode::Enter;
    map[GLFW_KEY_ESCAPE] = KeyCode::Escape;
    map[GLFW_KEY_BACKSPACE] = KeyCode::Backspace;
    map[GLFW_KEY_TAB] = KeyCode::Tab;
    
    map[GLFW_KEY_LEFT_SHIFT] = KeyCode::LeftShift;
    map[GLFW_KEY_RIGHT_SHIFT] = KeyCode::RightShift;
    map[GLFW_KEY_LEFT_CONTROL] = KeyCode::LeftCtrl;
    map[GLFW_KEY_RIGHT_CONTROL] = KeyCode::RightCtrl;
    map[GLFW_KEY_LEFT_ALT] = KeyCode::LeftAlt;
    map[GLFW_KEY_RIGHT_ALT] = KeyCode::RightAlt;

    // --- 方向键 ---
    map[GLFW_KEY_UP] = KeyCode::Up;
    map[GLFW_KEY_DOWN] = KeyCode::Down;
    map[GLFW_KEY_LEFT] = KeyCode::Left;
    map[GLFW_KEY_RIGHT] = KeyCode::Right;

    map[GLFW_MOUSE_BUTTON_1] = KeyCode::MouseLeft;
    map[GLFW_MOUSE_BUTTON_2] = KeyCode::MouseMiddle;
    map[GLFW_MOUSE_BUTTON_3] = KeyCode::MouseRight;

    // --- 鼠标键 (GLFW 鼠标键从 0 开始，通常对应 MouseLeft, Right, Middle) ---
    // 注意：GLFW 的鼠标键码和键盘键码不在同一个命名空间，但数值可能重叠或不连续
    // 这里假设我们将鼠标键也映射到 KeyCode 中，或者你需要单独处理
    // 如果 KeyCode 包含鼠标，这里需要映射。例如：
    // map[GLFW_MOUSE_BUTTON_0] = KeyCode::MouseLeft; 
    // 但通常建议鼠标和键盘分开处理，或者确保 GLFW_MOUSE_BUTTON_x 的值不会越界访问此数组
    // GLFW_MOUSE_BUTTON_0 是 0，会覆盖上面的 None? 
    // 【重要修正】：GLFW 的键盘键码最小是 0 (Unknown)，鼠标键码也是从 0 开始。
    // 如果混用，必须小心。通常做法：
    // 1. 只映射键盘。鼠标单独用 MouseButton 枚举。
    // 2. 或者，确保映射表足够大，并且区分上下文。
    
    // 为了简化，本例仅展示键盘映射。鼠标建议在 InputSystem 中单独用 GetMouseButton 处理。

    return map;
}();

class GLFWInputSystem : public IInputSystem
{
    private:
        GLFWwindow * _window;

        float _deltaScrollX = 0.f;
        float _prevScrollX = 0;
        float _currScrollX = 0;

        float _deltaScrollY = 0.f;
        float _prevScrollY = 0;
        float _currScrollY = 0;

        float _deltaMouseX = 0;
        float _currMouseX = 0;
        float _prevMouseX = 0;

        float _deltaMouseY = 0;
        float _currMouseY = 0;
        float _prevMouseY = 0;

        std::bitset<512> _prevKeys;
        std::bitset<512> _currKeys;

    public:
        explicit GLFWInputSystem(GLFWwindow * window):_window(window) 
        {
            glfwSetWindowUserPointer(window , this);
            glfwSetScrollCallback(window,ScrollCallback);
            glfwSetCursorPosCallback(window , MouseCursorCallback);
        }
        
        KeyCode ConvertFromKey (int originalKey) const override;
        void Update() override;

        bool GetKeyDown(KeyCode keyCode) const override;
        bool GetKeyPressed(KeyCode keyCode) const  override;
        bool GetKeyReleased(KeyCode keyCode) const override;



        glm::vec2 GetScroll() const override;
        glm::vec2 GetMousePos() const override;
        glm::vec2 GetDeltaMouse()const override;

        static void ScrollCallback(GLFWwindow* window, double xoffset, double yoffset) 
        {
            GLFWInputSystem* self = static_cast<GLFWInputSystem*>(glfwGetWindowUserPointer(window));
            if (self) {
                // 累加增量
                self->_currScrollX = xoffset;
                self->_currScrollY = yoffset; 
            }
        }
        static void MouseCursorCallback(GLFWwindow* window, double xpos, double ypos)
        {
            GLFWInputSystem * self = static_cast<GLFWInputSystem *>(glfwGetWindowUserPointer(window));
            if(self)
            {
                self->_currMouseX = xpos;
                self->_currMouseY = ypos;
            }
        }
};
