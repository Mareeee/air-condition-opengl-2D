#include <GL/glew.h>
#include <GLFW/glfw3.h>
#define _USE_MATH_DEFINES
#include <map>
#include "../Header/Vertices.h"
#include <cmath>
#include <ft2build.h>
#include FT_FREETYPE_H
#include "../Header/Util.h"
#include "../Header/FreeType.h"
#include <iostream>
#define NUM_SLICES 40
#define KLIMA_MAX 40
#define KLIMA_MIN -10
#define LAVOR_CAPACITY 10

bool klimaOn = false;
int screenWidth = 800, screenHeight = 800;
int vodaULavoru = 0, zeljenaTemperatura = 24, izmerenaTemperatura = 30;
float vodaAnim = 0.0f, precagaAnim = 0.0f;
double oldTickTime, oldTickTimeLavor;
double keyReleaseTime = 0.0, releaseDelay = 0.1;
unsigned kukaTexture, pahuljaTexture, vatraTexture, activeTexture;

GLFWcursor* cursor;
GLFWcursor* cursorPressed;

void updateTemperature(double tickTime) {
    if (tickTime - oldTickTime >= 2) {
        oldTickTime = tickTime;

        if (zeljenaTemperatura > izmerenaTemperatura) {
            izmerenaTemperatura += 1;
            activeTexture = vatraTexture;

        }
        else if (zeljenaTemperatura < izmerenaTemperatura) {
            izmerenaTemperatura -= 1;
            activeTexture = pahuljaTexture;
        }
        else {
            activeTexture = kukaTexture;
        }
    }
}

void puniLavor(double tickTime) {
    if (tickTime - oldTickTimeLavor >= 1) {
        oldTickTimeLavor = tickTime;

        if (vodaULavoru >= LAVOR_CAPACITY) {
            klimaOn = false;
        }
        else {
            vodaULavoru += 1;
        }
    }
}

void formVAOs(float* vertices, size_t size, unsigned int& VAO, int stride) {
    unsigned int VBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, size, vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, stride * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, stride - 2, GL_FLOAT, GL_FALSE, stride * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);
}

void drawRect(unsigned int rectShader, unsigned int VAOrect) {
    glUseProgram(rectShader);

    glUniform1f(glGetUniformLocation(rectShader, "uY"), 0.0f);

    glBindVertexArray(VAOrect);
    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
}

void drawRectMove(unsigned int rectShader, unsigned int VAOrect) {
    glUseProgram(rectShader);

    float target = klimaOn ? 0.02f : 0.0f;
    float dt = 0.05f;

    precagaAnim += (target - precagaAnim) * dt;

    glUniform1f(glGetUniformLocation(rectShader, "uY"), precagaAnim);
    glBindVertexArray(VAOrect);
    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
}

void drawCirc(unsigned int colorShader, unsigned int VAOcirc) {
    glUseProgram(colorShader);
    glUniform1f(glGetUniformLocation(colorShader, "klimaOn"), klimaOn);

    glBindVertexArray(VAOcirc);
    glDrawArrays(GL_TRIANGLE_FAN, 0, NUM_SLICES + 2);
}

void drawTexture(unsigned int textureShader, unsigned int VAOtexture) {
    glUseProgram(textureShader);
    glBindVertexArray(VAOtexture);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, activeTexture);

    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
}

void drawScalingVoda(unsigned int scalingShader, unsigned int VAOscaling, float verticesScaling[]) {
    glUseProgram(scalingShader);
    float yBottom = verticesScaling[1];
    float yTop = verticesScaling[7];
    float height = yTop - yBottom;

    float dt = 0.02f;

    vodaAnim += (vodaULavoru - vodaAnim) * dt;

    glUniform1f(glGetUniformLocation(scalingShader, "uA"), vodaAnim);
    glUniform1f(glGetUniformLocation(scalingShader, "yTop"), yTop);
    glUniform1f(glGetUniformLocation(scalingShader, "height"), height);

    glBindVertexArray(VAOscaling);
    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
}

void lampica_callback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        glfwSetCursor(window, cursorPressed);

        double xpos, ypos;
        glfwGetCursorPos(window, &xpos, &ypos);
        float xposNorm = (xpos / screenWidth) * 2 - 1;
        float yposNorm = -((ypos / screenHeight) * 2 - 1);

        if (xposNorm < 0.31f && xposNorm > 0.29f && yposNorm < ((0.45f + 0.475f) / 2) + 0.02f && yposNorm >((0.45f + 0.475f) / 2)) {
            klimaOn = !klimaOn;
        }
    }

    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE) {
        glfwSetCursor(window, cursor);
    }
}

void preprocessTexture(unsigned& texture, const char* filepath) {
    texture = loadImageToTexture(filepath);
    glBindTexture(GL_TEXTURE_2D, texture);

    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void handleKlima(unsigned int textShader, GLFWwindow* window, double initFrameTime) {
    if (klimaOn) {
        RenderText(textShader, std::to_string(zeljenaTemperatura) + "°C", screenWidth - 1220.0f, screenHeight - 180.0f, 2.0f, 1.0f, 0.0f, 0.0f, 0.7f, screenWidth, screenHeight);
        RenderText(textShader, std::to_string(izmerenaTemperatura) + "°C", screenWidth - 1020.0f, screenHeight - 180.0f, 2.0f, 1.0f, 0.0f, 0.0f, 0.7f, screenWidth, screenHeight);

        if (glfwGetTime() - keyReleaseTime >= releaseDelay) {
            keyReleaseTime = glfwGetTime();

            if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
                zeljenaTemperatura >= KLIMA_MAX ? zeljenaTemperatura = KLIMA_MAX : zeljenaTemperatura += 1;
            }

            if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
                zeljenaTemperatura <= KLIMA_MIN ? zeljenaTemperatura = KLIMA_MIN : zeljenaTemperatura -= 1;
            }
        }

        updateTemperature(initFrameTime);
        puniLavor(initFrameTime);
    }
    else {
        activeTexture = NULL;
    }
}

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);
    screenWidth = mode->width;
    screenHeight = mode->height;

    GLFWwindow* window = glfwCreateWindow(screenWidth, screenHeight, "Klima", NULL, NULL);
    if (window == NULL) return endProgram("Prozor nije uspeo da se kreira.");
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    glfwSetMouseButtonCallback(window, lampica_callback);
    cursorPressed = loadImageToCursor("Resources/cursorpress.png");
    cursor = loadImageToCursor("Resources/cursor.png");
    glfwSetCursor(window, cursor);

    if (glewInit() != GLEW_OK) return endProgram("GLEW nije uspeo da se inicijalizuje.");

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    preprocessTexture(pahuljaTexture, "Resources/pahulja.png");
    preprocessTexture(vatraTexture, "Resources/vatra.png");
    preprocessTexture(kukaTexture, "Resources/kuka.png");

    unsigned int rectShader = createShader("Shaders/rect.vert", "Shaders/rect.frag");
    unsigned int textShader = createShader("Shaders/text.vert", "Shaders/text.frag");
    unsigned int colorShader = createShader("Shaders/color.vert", "Shaders/color.frag");
    unsigned int scalingShader = createShader("Shaders/scaling.vert", "Shaders/scaling.frag");
    unsigned int textureShader = createShader("Shaders/texture.vert", "Shaders/texture.frag");

    initTextRendering("Resources/arial.ttf", 24, textShader);

    std::map<std::string, float*> verticies = getVerticesMap();
    std::map<std::string, size_t> sizes = getVerticesSizes();

    unsigned int VAOrect, VAOverticesInfoDisplay1, VAOverticesInfoDisplay2, VAOverticesInfoDisplay3, VAOverticesPrečaga, VAOverticesPrečagaCover, VAOverticesLampica, VAOLavor, VAOVoda, VAOverticesInfoDisplay3Background;
    formVAOs(verticies["verticesRect"], sizes["verticesRect"], VAOrect, 6);
    formVAOs(verticies["verticesInfoDisplay1"], sizes["verticesInfoDisplay1"], VAOverticesInfoDisplay1, 6);
    formVAOs(verticies["verticesInfoDisplay2"], sizes["verticesInfoDisplay2"], VAOverticesInfoDisplay2, 6);
    formVAOs(verticies["verticesLavor"], sizes["verticesLavor"], VAOLavor, 6);
    formVAOs(verticies["verticesVoda"], sizes["verticesVoda"], VAOVoda, 6);
    formVAOs(verticies["verticesPrečaga"], sizes["verticesPrečaga"], VAOverticesPrečaga, 6);
    formVAOs(verticies["verticesPrečagaCover"], sizes["verticesPrečagaCover"], VAOverticesPrečagaCover, 6);
    formVAOs(verticies["verticesInfoDisplay3Background"], sizes["verticesInfoDisplay3Background"], VAOverticesInfoDisplay3Background, 6);
    formVAOs(verticies["verticesLampica"], sizes["verticesLampica"], VAOverticesLampica, 6);
    formVAOs(verticies["verticesInfoDisplay3"], sizes["verticesInfoDisplay3"], VAOverticesInfoDisplay3, 4);

    glClearColor(0.2f, 0.8f, 0.6f, 1.0f);

    while (!glfwWindowShouldClose(window))
    {
        double initFrameTime = glfwGetTime();

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) break;
        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) vodaULavoru = 0, vodaAnim = 0;

        glClear(GL_COLOR_BUFFER_BIT);

        drawRect(rectShader, VAOrect);
        drawRect(rectShader, VAOverticesInfoDisplay1);
        drawRect(rectShader, VAOverticesInfoDisplay2);
        drawRect(rectShader, VAOverticesInfoDisplay3Background);
        drawRect(rectShader, VAOLavor);
        drawRect(rectShader, VAOverticesPrečagaCover);
        drawRectMove(rectShader, VAOverticesPrečaga);
        drawTexture(textureShader, VAOverticesInfoDisplay3);
        drawScalingVoda(scalingShader, VAOVoda, verticies["verticesVoda"]);
        drawCirc(colorShader, VAOverticesLampica);
        RenderText(textShader, "Marko Cvijanovic - SV75/2022", 10.0f, screenHeight - 30.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.7f, screenWidth, screenHeight);

        handleKlima(textShader, window, initFrameTime);

        glfwSwapBuffers(window);
        glfwPollEvents();

        while (glfwGetTime() - initFrameTime < 1 / 75.0) {}
    }
    glDeleteProgram(rectShader);
    glDeleteProgram(textureShader);
    glDeleteProgram(scalingShader);
    glDeleteProgram(colorShader);
    glDeleteProgram(textShader);

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}