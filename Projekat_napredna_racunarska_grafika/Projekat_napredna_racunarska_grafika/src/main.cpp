#include "Shader.h"
#include "Buffers/EBO.h"
#include "Buffers/VAO.h"
#include <GLFW/glfw3.h>


GLfloat vertexData[] {
    0.0f,  0.5f, 1.0f, 0.0f, 0.0f,
   -0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
    0.5f, -0.5f, 0.0f, 0.0f, 1.0f
};

GLuint indices[]{ 0, 1, 2 };

void localTerminate(int exitNumber, const char* message);
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void process_input(GLFWwindow* window);

int main()
{
    Logger::Init();
    glfwInit();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(800, 800, "Triangle", NULL, NULL);
    if (window == NULL)
        localTerminate(-1, "Prozor nije kreiran.");

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    gladLoadGL();

    Shader shader("assets/Shaders/default.vert", "assets/Shaders/default.frag");

    VAO<GLfloat> VAO;
    VAO.Bind();

    VBO<GLfloat> VBO(sizeof(vertexData), vertexData);
    EBO<GLuint> EBO(sizeof(indices), indices);

    VAO.LinkAttrib(VBO, 0, 2, GL_FLOAT, 5 * sizeof(GLfloat), (void*)0);
    VAO.LinkAttrib(VBO, 1, 3, GL_FLOAT, 5 * sizeof(GLfloat), (void*)(2 * sizeof(GLfloat)));

    VAO.Unbind();
    VBO.Unbind();
    EBO.Unbind();

    while (!glfwWindowShouldClose(window))
    {
        process_input(window);

        glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        shader.Activate();
        VAO.Bind();

        glDrawElements(GL_TRIANGLES, 3, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    VAO.Delete();
    EBO.Delete();
    VBO.Delete();
    shader.Delete();

    glfwDestroyWindow(window);
    glfwTerminate();

	return 0;
}

void localTerminate(int exitNumber, const char* message) 
{
    LOG_ERR(message);
    glfwTerminate();
    exit(exitNumber);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void process_input(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}