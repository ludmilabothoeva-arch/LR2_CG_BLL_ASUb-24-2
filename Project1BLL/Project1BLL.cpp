
#define GLEW_DLL
#define GLFW_DLL

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include "Header.h"

float point[] = 
{
0.0f, 0.5f, 0.0f,
-0.4f, 0.2f, 0.0f,
-0.4f, -0.4f, 0.0f,
0.4f, -0.4f, 0.0f,
0.4f, 0.2f, 0.0f
};

GLuint index[] = { 0, 1, 2, 3, 4 };

int main()
{
    if (!glfwInit()) {
        fprintf(stderr, "ERROR: could not start GLFW3.\n");
        return 1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* MyWindow = glfwCreateWindow(512, 512, "MyWindow", NULL, NULL);
   
    if (!MyWindow) {
        glfwTerminate();
        return 1;
    }

    glewExperimental = GL_TRUE; 
    glfwMakeContextCurrent(MyWindow);
    
    GLenum ret = glewInit();
    if (GLEW_OK != ret) {
        fprintf(stderr, "ERROR: %s\n", glewGetErrorString(ret));
        return 1;
    }
   
    GLuint vAo, vBo, Ebo;   
    glGenVertexArrays(1, &vAo);    
    glGenBuffers(1, &vBo);   
    glGenBuffers(1, &Ebo);

    
    glBindVertexArray(vAo);    
    glBindBuffer(GL_ARRAY_BUFFER, vBo); 
    glBufferData(GL_ARRAY_BUFFER, sizeof(point), point, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, Ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(index), index, GL_STATIC_DRAW);
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), 0);
    glEnableVertexAttribArray(0);
    
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    
    glBindVertexArray(0);

    SimpleShader shader;
    if (!shader.loadFromFiles("vertex.txt", "fragment.txt")) {
        fprintf(stderr, "ERROR: Failed to load shaders\n");
        return 1;
    }
    
    while (!glfwWindowShouldClose(MyWindow)) {

        glfwPollEvents();

        float timeValue = glfwGetTime();
        float redValue = (sin(timeValue) + 1.0f) / 2.0f;
        float greenValue = (cos(timeValue) + 1.0f) / 2.0f;

        glClearColor(0.8, 0.2, 0.7, 0);
        glClear(GL_COLOR_BUFFER_BIT);
        
        shader.use();
        shader.setUniform("ourColor", redValue, greenValue, 1.0f, 1.0f);

        glBindVertexArray(vAo);
       
        glDrawElements(GL_TRIANGLE_FAN, 5, GL_UNSIGNED_INT, 0);
        glfwSwapBuffers(MyWindow);

    }
    glfwTerminate();
    return 0;
}


