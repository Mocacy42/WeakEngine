#pragma once
#include "Time.h"
#include "IInputSystem.h"
#include <memory>
#include <filesystem>
#include "GLFWInputSystem.h"

enum InputEnum{
    GLFW,
    SDL2
};
class Engine 
{
    public:

        Engine(GLFWwindow * window) : _window(window) {}
        static std::string WorkDirectory;
        inline void SetInputSystem(InputEnum value)
        {
            switch (value)
            {
                case InputEnum::GLFW:
                    _input = std::make_unique<GLFWInputSystem>(_window);
                    break;
                case InputEnum::SDL2:

                    break;
                default:
                    _input = std::make_unique<GLFWInputSystem>(_window);
                    break;
            }
        }

        inline void Init()
        {
            WorkDirectory = std::filesystem::current_path().string();
        }

        inline void Update ()
        {
            Time::Update();
            if(_input)
                _input->Update();
        }
        inline const IInputSystem* GetInputSystem() const 
        {
            return _input.get(); 
        }


    private:
        std::unique_ptr<IInputSystem> _input;
        GLFWwindow * _window;
        
};