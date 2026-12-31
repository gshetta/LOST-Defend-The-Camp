#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "game.h"
#include "audio.h"
#include <algorithm>
#include <cmath>

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>

const char *vertexShaderSource = R"(
#version 330 core
layout(location=0) in vec3 aPos;
layout(location=1) in vec3 aColor;
out vec3 vColor;
uniform mat4 u_Transform;
void main() { gl_Position=u_Transform*vec4(aPos,1.0); vColor=aColor; }
)";
const char *fragmentShaderSource = R"(
#version 330 core
in vec3 vColor;
out vec4 FragColor;
void main() { FragColor=vec4(vColor,1.0); }
)";

GLuint compileShader(GLenum type, const char *shaderSource)
{
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &shaderSource, nullptr);
    glCompileShader(shader);

    int success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char infoLog[2048];
        glGetShaderInfoLog(shader, 2048, nullptr, infoLog);
        std::cerr << "Shader compile error: " << infoLog << std::endl;
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}

int g_screenWidth = 1280, g_screenHeight = 720;
int viewX = 0, viewY = 0, viewW = 1280, viewH = 720;
double mouseX = -1, mouseY = -1;
bool mousePressed = false;
void framebufferSizeCallback(GLFWwindow *, int w, int h)
{
    g_screenWidth = w;
    g_screenHeight = h;
    float scale = std::min(w / WORLD_W, h / WORLD_H);
    viewW = int(WORLD_W * scale);
    viewH = int(WORLD_H * scale);
    viewX = (w - viewW) / 2;
    viewY = (h - viewH) / 2;
    glViewport(viewX, viewY, viewW, viewH);
}
void updateMouse(GLFWwindow *window)
{
    double x, y;
    int w, h;
    glfwGetCursorPos(window, &x, &y);
    glfwGetWindowSize(window, &w, &h);
    if (w <= 0 || h <= 0 || viewW <= 0 || viewH <= 0)
    {
        mouseX = mouseY = -1;
        return;
    }
    mouseX = (x * g_screenWidth / w - viewX) * WORLD_W / viewW;
    mouseY = ((h - y) * g_screenHeight / h - viewY) * WORLD_H / viewH;
}

int main()
{
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif

    GLFWwindow *window =
        glfwCreateWindow(g_screenWidth, g_screenHeight, "LOST - Defend the Camp", nullptr, nullptr);
    if (!window)
    {
        std::cerr << "Failed to create window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetKeyCallback(window, keyCallback);
    glfwSetWindowFocusCallback(window, focusCallback);
    glfwSetWindowSizeLimits(window, 800, 450, GLFW_DONT_CARE, GLFW_DONT_CARE);

    int framebufferWidth, framebufferHeight;
    glfwGetFramebufferSize(window, &framebufferWidth, &framebufferHeight);
    framebufferSizeCallback(window, framebufferWidth, framebufferHeight);

    GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexShaderSource);
    GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);
    if (vertexShader == 0 || fragmentShader == 0)
    {
        if (vertexShader != 0)
            glDeleteShader(vertexShader);
        if (fragmentShader != 0)
            glDeleteShader(fragmentShader);
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    int success;
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success)
    {
        char infoLog[2048];
        glGetProgramInfoLog(shaderProgram, 2048, nullptr, infoLog);
        std::cerr << "Shader link error: " << infoLog << std::endl;
        glDeleteProgram(shaderProgram);
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    GLuint VAO, VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    GLint locTransform = glGetUniformLocation(shaderProgram, "u_Transform");
    glm::mat4 projection = glm::ortho(0.0f, WORLD_W, 0.0f, WORLD_H, -1.0f, 1.0f);
    glUseProgram(shaderProgram);
    glUniformMatrix4fv(locTransform, 1, GL_FALSE, glm::value_ptr(projection));
    glClearColor(0.025f, 0.035f, 0.04f, 1.0f);
    vertices.reserve(350000);

    initAudio();
    double lastFrame = glfwGetTime();
    bool mouseWasDown = false;

    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();
        updateMouse(window);

        bool mouseDown = glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
        mousePressed = mouseDown && !mouseWasDown;
        mouseWasDown = mouseDown;

        double currentFrame = glfwGetTime();
        float deltaTime = float(currentFrame - lastFrame);
        lastFrame = currentFrame;
        if (deltaTime > 0.04f)
            deltaTime = 0.04f;

        if (screen == Screen::Cutscene)
        {
            cutsceneTime += deltaTime;
            if (cutsceneTime >= 20)
                screen = Screen::Playing;
        }

        if (screen == Screen::Playing)
        {
            bool duckHeld = glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS ||
                            glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS;
            setDucking(duckHeld);
            updateGame(deltaTime);
        }

        updateAudio();
        vertices.clear();
        if (screen == Screen::Menu)
            drawMenu(window);
        else if (screen == Screen::SoundSettings)
            drawSoundSettings();
        else if (screen == Screen::Cutscene)
            drawCutscene();
        else if (screen == Screen::Playing)
            drawPlaying();
        else
        {
            bool savedClick = mousePressed;
            mousePressed = false;
            drawPlaying();
            mousePressed = savedClick;
            drawPauseOrResultMenu(deltaTime);
        }

        glClear(GL_COLOR_BUFFER_BIT);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_DYNAMIC_DRAW);
        glDrawArrays(GL_TRIANGLES, 0, GLsizei(vertices.size()));
        glfwSwapBuffers(window);
    }

    closeAudio();
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}

