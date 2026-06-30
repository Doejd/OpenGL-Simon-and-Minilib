#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <random>
#include <iostream>

#include "../Headers/shaderClass.h"
#include "../Headers/Rect.h"
#include "../Headers/Timer.h"

Rect RedButtonRect(175, 100, 200, 200, Color(122, 0, 0));
Rect GreenButtonRect(425, 100, 200, 200, Color(0, 122, 0));
Rect YellowButtonRect(175, 350, 200, 200, Color(122, 122, 0));
Rect BlueButtonRect(425, 350, 200, 200, Color(0,0, 122));

Timer pulseTimer(0.3);
Timer waitTimer(0.5);

int curIdx = 0;
int endIdx = 1;
std::string pattern = "";
std::string playerPattern = "";
bool showing_pattern{false};
bool is_pulsing{false};

void framebuffer_size_callback(GLFWwindow *window, const int width, const int height) {glViewport(0, 0, width, height);}

void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) glfwSetWindowShouldClose(window, GLFW_TRUE);
}

void createPulse(char rectToPulse) {
    if (is_pulsing) return;
    switch (rectToPulse) {
        case 'r': RedButtonRect.color = Color(255, 0, 0); break;
        case 'g': GreenButtonRect.color = Color(0, 255, 0); break;
        case 'y': YellowButtonRect.color = Color(255, 255, 0); break;
        case 'b': BlueButtonRect.color = Color(0, 0, 255); break;
        default: throw std::runtime_error("This char is not from the string rgyb");
    }
    is_pulsing = true;
    pulseTimer.startTimer();
}

void ResetColors() {
    RedButtonRect.color = Color(122, 0, 0);
    GreenButtonRect.color = Color(0, 122, 0);
    YellowButtonRect.color = Color(122, 122, 0);
    BlueButtonRect.color = Color(0, 0, 122);
    is_pulsing = false;
}

void doNextPulseOfPattern() {
    if (curIdx >= endIdx) {
        showing_pattern = false;
        return;
    }
    showing_pattern = true;
    createPulse(pattern[curIdx]);
    curIdx++;
    waitTimer.startTimer();
}

void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS && !showing_pattern && !is_pulsing) {
        double xpos, ypos;
        glfwGetCursorPos(window, &xpos, &ypos);
        Point mousePos(xpos, ypos);

        if (RedButtonRect.collidepoint(&mousePos)) {createPulse('r'); playerPattern += 'r';}
        if (GreenButtonRect.collidepoint(&mousePos)) {createPulse('g'); playerPattern += 'g';}
        if (YellowButtonRect.collidepoint(&mousePos)) {createPulse('y'); playerPattern += 'y';}
        if (BlueButtonRect.collidepoint(&mousePos)) {createPulse('b'); playerPattern += 'b';}
    }
}

int main() {
    srand(time(nullptr));
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    glm::mat4 projection = glm::ortho(
    0.0f, 800.0f,
    600.0f, 0.0f,
    -1.0f, 1.0f
    );

    GLFWwindow* window = glfwCreateWindow(800, 600, "Simon", NULL, NULL);
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetKeyCallback(window, key_callback);
    glfwSetMouseButtonCallback(window, MouseButtonCallback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    glViewport(0, 0, 800, 600);
    {
        Shader shaderProgram("../Shaders/default.vert", "../Shaders/default.frag");

        RectRenderer RectangleRenderer;

        constexpr char patternMatch[4] = {'r', 'g', 'y', 'b'};

        for (int i{0}; i < 30; i++) pattern += patternMatch[rand() % 4];

        const GLuint projectionID = glGetUniformLocation(shaderProgram.ID, "projection");
        const GLuint colorID = glGetUniformLocation(shaderProgram.ID, "color");
        const GLuint offsetID = glGetUniformLocation(shaderProgram.ID, "offset");
        const GLuint sizeID = glGetUniformLocation(shaderProgram.ID, "size");
        while (!glfwWindowShouldClose(window)) {
            glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);
            shaderProgram.Activate();
            glUniformMatrix4fv(projectionID, 1, GL_FALSE, &projection[0][0]);
            glUniform2f(offsetID, 0, 0);
            glUniform2f(sizeID, 1.0f, 1.0f);
            waitTimer.onTimerTimeout(&doNextPulseOfPattern);
            pulseTimer.onTimerTimeout(&ResetColors);
            if (playerPattern.length() > pattern.length() || (!playerPattern.empty() && playerPattern[playerPattern.length() - 1] != pattern[playerPattern.length() - 1])) {
                std::cout << "Player lost" << std::endl;
                playerPattern.clear();
                pattern.clear();
                for (int i{0}; i < 30; i++) pattern += patternMatch[rand() % 4];
                endIdx = 1;
                curIdx = 0;
                waitTimer.startTimer();
            }
            if (playerPattern == pattern.substr(0, endIdx)) {
                std::cout << "Player won round " << endIdx << std::endl;
                playerPattern.clear();
                if (++endIdx >= pattern.length()) endIdx = 30;
                curIdx = 0;
                waitTimer.startTimer();
            }
            RectangleRenderer.draw(&RedButtonRect, colorID);
            RectangleRenderer.draw(&GreenButtonRect, colorID);
            RectangleRenderer.draw(&YellowButtonRect, colorID);
            RectangleRenderer.draw(&BlueButtonRect, colorID);
            glfwSwapBuffers(window);
            glfwPollEvents();
        }
    }
    glfwSetKeyCallback(window, nullptr);
    glfwSetMouseButtonCallback(window, nullptr);
    glfwSetFramebufferSizeCallback(window, nullptr);

    glfwMakeContextCurrent(nullptr);
    glfwDestroyWindow(window);

    glfwTerminate();
    return 0;
}