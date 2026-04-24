#define GLFW_INCLUDE_NONE 
#define STB_IMAGE_IMPLEMENTATION
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <iostream>
#include "Core/Time.h"
#include "Core/GLFWInputSystem.h"
#include <memory>
#include "Core/Engine.h"

#include "Render/Mesh.h"
#include "Render/Material.h"
#include "Render/Shader.h"
#include "Render/Camera.h"
#include "Render/Renderer.h"
int main()
{
    if(!glfwInit())
    {
        std::cout<< "GLFW Failed Init"<<std::endl;
        return -1;
    }
    std::cout << "GLFW Init Success" << std::endl;
    
    // 创建窗口
    GLFWwindow * window = glfwCreateWindow(800, 600, "Engine" , nullptr, nullptr);
    if(!window)
    {
        std::cout<< "GLFW Failed Create Window"<<std::endl;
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

    glClearColor(0.4f, 0.4f, 0.4f, 1.0f);

    // configure
    Engine engine(window);
    engine.SetInputSystem(InputEnum::GLFW);

    std::shared_ptr<Shader>testshader =std::make_shared<Shader>("D:/Coding/WeakEngine/Game/Shaders/vertex.glsl",
        "D:/Coding/WeakEngine/Game/Shaders/fragment.glsl");

    std::shared_ptr<Material> mat = std::make_shared<Material>(testshader);

    Vertex _vertex1; _vertex1.Position = glm::vec3(-1.0f, 1.0f, 0.f);  _vertex1.Texcoord0 = glm::vec2(0.0f, 1.0f );//lt 
    Vertex _vertex2; _vertex2.Position = glm::vec3(1.0f, 1.0f, 0.f);   _vertex2.Texcoord0 = glm::vec2(1.0f, 1.0f );//rt
    Vertex _vertex3; _vertex3.Position = glm::vec3(1.0f, -1.0f, 0.f);  _vertex3.Texcoord0 = glm::vec2(1.0f, 0.0f );//rb
    Vertex _vertex4; _vertex4.Position = glm::vec3(-1.0f, -1.0f, 0.f); _vertex4.Texcoord0 = glm::vec2(0.0f, 1.0f );// lb
    Vertex _vertex5; _vertex5.Position = glm::vec3(-0.5f, 0.5f, -3.f); _vertex5.Texcoord0 = glm::vec2(0.0f, 1.0f ); //lt
    Vertex _vertex6; _vertex6.Position = glm::vec3(0.5f, 0.5f, -3.f);  _vertex6.Texcoord0 = glm::vec2(1.0f, 1.0f );//rt
    Vertex _vertex7; _vertex7.Position = glm::vec3(0.5f, -0.5f, -3.f); _vertex7.Texcoord0 = glm::vec2(1.0f, 0.0f ); //rb
    Vertex _vertex8; _vertex8.Position = glm::vec3(-0.5f, -0.5f,-3.f); _vertex8.Texcoord0 = glm::vec2(0.0f, 0.0f );// lb
    std::vector<Vertex> vertices = {_vertex1, _vertex2, _vertex3, _vertex4,
                                    _vertex5,_vertex6,_vertex7,_vertex8};
    std::vector<unsigned int> indices = {

    4, 5, 6,  6, 7, 4,

    1, 2, 3,  3, 0, 1,

    0, 3, 7,  7, 4, 0,

    1, 5, 4,  4, 0, 1,
    3, 2, 6,  6, 7, 3,

    0, 4, 5,  5, 1, 0
    };
    std::shared_ptr< Mesh> mesh = std::make_shared<Mesh>(vertices, indices);

    std::shared_ptr<Texture> tex = std::make_shared<Texture>();
    tex->LoadTexture("D:/Coding/WeakEngine/Game/photo.jpg");

    Renderer renderer;
    renderer.SetMesh(mesh);
    renderer.SetMaterial(mat);
    
    Camera camera;
    camera.Position.z = 5;
    
    mat->SetMat4("uModel",glm::mat4(1.0f));
    mat->SetMat4("uView",camera.GetViewMat());
    mat->SetMat4("uProjection",camera.GetProjectionMat());
    mat->SetTexture("uTexture",tex);
    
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
       

        renderer.Render();


        glfwSwapBuffers(window);
    }

    glfwTerminate();
    return 0;
    
}