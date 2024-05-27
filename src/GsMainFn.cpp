#include <iostream>
#include "Include.h"
#include "Render/VAO.h"
#include "Render/Texture.h"
#include "Render/TextureManager.h"

/*Бібліотеки для ТЕСТОВИЙ КОД*/ 
#include <thread>
#include<glm/glm.hpp>
#include<glm/gtc/matrix_transform.hpp>
#include<glm/gtc/type_ptr.hpp>
#include<glm/gtx/rotate_vector.hpp>
#include<glm/gtx/vector_angle.hpp>

//Ширина вікна
#define WidthW 720
//Висота вікна
#define HeightW 480

std::vector<gs::Grafix::Vertex> vertices = {
    gs::Grafix::Vertex{glm::vec3(0.0f, 0.5f, 0.0f), glm::vec3(1.0f, 0.0f, 0.0f), glm::vec2(0.5f, 1.0f)},
                                              // \/ Змінено з 0,0 на 0,01
    gs::Grafix::Vertex{glm::vec3(-0.5f, -0.5f, 0.0f), glm::vec3(0.0f, 1.0f, 1.0f), glm::vec2(0.0f, 0.0f)},
    gs::Grafix::Vertex{glm::vec3(0.5f, -0.5f, 0.0f), glm::vec3(1.0f, 0.0f, 1.0f), glm::vec2(1.0f, 0.0f)}
};

std::vector<GLuint> indices = {
    0,1,2
};
int main() {
    //GLFWwindow* window;
    /* Initialize the library */
    if (!glfwInit())
        return -1;
    gs::Window win(WidthW, HeightW, "Hi");

    //Встановлення версії OpenGL (major,minor)
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    //Втсановлення роботи OpenGL в режимі Core(робота лише з сучасними можливостями) 
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    // Заповнення контексту вікна
   
    bool full = false;
    bool keyPress = false;

    std::thread th([&] {
        glfwMakeContextCurrent(win.GetWinPtr());
        //Завантаження OpenGL
        gladLoadGL();
        glViewport(0, 0, WidthW, HeightW);

    /*ТЕСТ ГРАФІКИ*/

    gs::Grafix::Shader shaderProgram("assetc/Shaders/default.vert", "assetc/Shaders/default.frag");

    gs::Grafix::VAO VAO1;
    VAO1.Bind();

    gs::Grafix::VBO VBO1(vertices);
    gs::Grafix::EBO EBO1(indices);

    VAO1.LinkAttrib(VBO1, 0, 3, GL_FLOAT, sizeof(gs::Grafix::Vertex), (void*)0);
    VAO1.LinkAttrib(VBO1, 1, 3, GL_FLOAT, sizeof(gs::Grafix::Vertex), (void*)(3 * sizeof(float)));
    VAO1.LinkAttrib(VBO1, 2, 2, GL_FLOAT, sizeof(gs::Grafix::Vertex), (void*)(6 * sizeof(float)));

    VAO1.Unbind();
    VBO1.Unbind();
    EBO1.Unbind();
    
    
    gs::Grafix::Texture::TextureManager TexManager;

    gs::Grafix::Texture::TextureParametrs  TexParamRGBA(GL_TEXTURE_2D, GL_RGBA, GL_UNSIGNED_BYTE, GL_NEAREST, GL_NEAREST, GL_REPEAT,GL_REPEAT);
    gs::Grafix::Texture::TextureParametrs  TexParamRGB(GL_TEXTURE_2D, GL_RGB, GL_UNSIGNED_BYTE, GL_NEAREST, GL_NEAREST, GL_REPEAT,GL_REPEAT);

    if (!TexManager.LoadTexture("assetc/Textures/pop_cat.png", "popCat", TexParamRGBA))
    {
        std::cout << "^^^[ERROR!]^^^";
    }
    if (!TexManager.LoadTexture("assetc/Textures/widepeepoHappy.png", "wdpeepo", TexParamRGB))
    {
        std::cout << "^^^[ERROR!]^^^";
    }

    TexManager.LinkTextureUnit(shaderProgram, "tex0", 0);

    /*gs::Grafix::Texture pop("assetc/Textures/pop_cat.png", GL_TEXTURE_2D, 0, GL_RGBA, GL_UNSIGNED_BYTE);
    pop.texUnit(shaderProgram, "tex0", 0);*/

    
    /* Loop until the user closes the window */

    // область обрізання
    float change = 0.0;
    //
    
    //FPS
    glfwSwapInterval(0);
    const double maxFPS = 60.0;
    const double maxPeriod = 1.0 / maxFPS;  // приблизно ~ 16.666 мс

    bool running = true;
    double lastTime = 0.0;
    //

    bool swp = false;

    GLuint renderBuffer;
    glGenRenderbuffers(1, &renderBuffer);

    GLuint frameBuffer;
    glGenFramebuffers(1, &frameBuffer);
    while (!glfwWindowShouldClose(win.GetWinPtr()))
    {

        //FPS
        double time = glfwGetTime();
        double deltaTime = time - lastTime;
        if (deltaTime >= 1.0 / 120.0){
        //120 раз в секунду
            if (change >= 360.0) { change = 0; swp = !swp; }
            change += 0.00005;
        }
        if (deltaTime >= maxPeriod) {
            lastTime = time;
            /* Render here */
            glClear(GL_COLOR_BUFFER_BIT);

            shaderProgram.Activate();

            if (!TexManager.Bind(0, "popCat")) { win.Close(); };
            VAO1.Bind();


            /*ТЕСТОВИЙ КОД*/ /*Код для зміни розміру виводу і співвіднощення сторін для вікна*/
        


            int width, height;
            glfwGetFramebufferSize(win.GetWinPtr(), &width, &height); // отримання розміру буфера виводу
        
            float unscale = 1;

            width = width / unscale;
            height = height / unscale;
            glViewport(0, 0, width, height); //встановлення нової області виводу
            float k = (float)height / width; //Вирахування коефіцієнту співвідношення сторін відносно ширини x
            // Модель
            glm::mat4 Model = glm::mat4(1.0f);

            // Обертання
            float angle_in_radians = glm::radians(change); // перетворення градусів в радіани
            glm::vec3 axis_of_rotation;
            if (swp) {
                axis_of_rotation = glm::vec3(-1, 0, 0); // вісь обертання, наприклад (0, 1, 0)
            }
            else {
                axis_of_rotation = glm::vec3(1, 1, 1);
            }
            Model = glm::rotate(Model, angle_in_radians, axis_of_rotation);

            glm::mat4 projection; //матриця  проекції
            glm::mat4 view = glm::mat4(1.0); //матриця виду
            view = glm::translate(view, glm::vec3(0.0, 0.0, -1.0)); //встановлення точки виду
            projection = glm::ortho(-1.0f / k, 1.0f / k, -1.0f, 1.0f, 0.0f, 10.0f); // матриця ортогональної проекції
            //perspective(glm::radians(45.0f), (float)WidthW / HeightW, 0.0f, 100.0f);
        
            projection = projection * view * Model; //перемноження матриці проекції з матрицею виду
        
            // Встановлення ортогональної матриці для шейдеру
            glUniformMatrix4fv(glGetUniformLocation(shaderProgram.ID, "proj"), 1, GL_FALSE, glm::value_ptr(projection));
            /*ТЕСТОВИЙ КОД*/


            // Створіть Renderbuffer
           
            glBindRenderbuffer(GL_RENDERBUFFER, renderBuffer);
            glRenderbufferStorage(GL_RENDERBUFFER, GL_RGBA, width, height);

            // Створіть Framebuffer і прив'яжіть до нього Renderbuffer
            
            glBindFramebuffer(GL_FRAMEBUFFER, frameBuffer);
            glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, renderBuffer);
            glClearColor(0.0f, 0.0f, 0.0f, 0.0f); // Set the clear color
            glClear(GL_COLOR_BUFFER_BIT); // Clear the color buffer with the clear color
            glDrawElements(GL_TRIANGLES, sizeof(indices) / sizeof(int), GL_UNSIGNED_INT, 0);

            glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
            glBindFramebuffer(GL_READ_FRAMEBUFFER, frameBuffer);
            glBlitFramebuffer(0, 0, width, height, 0, 0, width * unscale, height * unscale, GL_COLOR_BUFFER_BIT, GL_NEAREST);
            /* Swap front and back buffers */
            glfwSwapBuffers(win.GetWinPtr());
            TexManager.Unbind(GL_TEXTURE_2D);
        }

    }
    
    VAO1.Delete();
    VBO1.Delete();
    EBO1.Delete();
    TexManager.Delete("popCat");
    TexManager.Delete("wdpeepo");
    });
    while (!glfwWindowShouldClose(win.GetWinPtr()))
    {
        /* Poll for and process events */
        glfwWaitEvents();
        gs::Window::PollEvents();
        if (glfwGetKey(win.GetWinPtr(), GLFW_KEY_ESCAPE) == GLFW_PRESS) win.Close();
        if (glfwGetKey(win.GetWinPtr(), GLFW_KEY_F) == GLFW_PRESS && !keyPress) {
            full = !full;
            win.SetResetWinFullScreen(full);
            keyPress = true;
        }
        else if (glfwGetKey(win.GetWinPtr(), GLFW_KEY_F) == GLFW_RELEASE && keyPress) {
            keyPress = false;
        };
    }
    th.join();
    
    

    glfwTerminate();
    return 0;
}