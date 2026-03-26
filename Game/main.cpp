#define GLFW_INCLUDE_NONE 
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <iostream>
#include "Core/Time.h"
#include "Core/GLFWInputSystem.h"
#include <memory>
#include "Core/Engine.h"

int main()
{
    if(!glfwInit())
    {
        std::cout<< "GLFW Failed Init\n";
        return -1;
    }
    
    // 创建窗口
    GLFWwindow * window = glfwCreateWindow(800, 600, "Engine" , nullptr, nullptr);
    if(!window)
    {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    std::cout<< "GLFW Context Create\n";

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD\n";
        return -1;
    }
    std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "Renderer: " << glGetString(GL_RENDERER) << std::endl;
    std::cout << "Start Main Loop...\n";

    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);

    Engine engine(window);
    engine.SetInputSystem(InputEnum::GLFW);

    // Main Loop
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        engine.Update();
        if(engine.GetInputSystem()->GetKeyDown(KeyCode::Escape))
        {
            glfwSetWindowShouldClose(window, true);
        }
        
        if(engine.GetInputSystem()->GetKeyDown(KeyCode::C))
            std::cout<< engine.GetInputSystem()->GetMousePos().x << " " <<engine.GetInputSystem()->GetMousePos().y << "\n";

        glClear(GL_COLOR_BUFFER_BIT);
        glfwSwapBuffers(window);
    }

    glfwTerminate();
    return 0;
    
}