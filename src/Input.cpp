#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "Input.h"
#include "HUD.h"

ViewMode g_viewMode = VIEW_PERSPECTIVE;
bool g_thirdPerson = false;
bool g_interactRequested = false;
int  g_sceneRequest = 0;
bool g_horror = false;
int  g_lightLevel = 0;
bool g_dirLightOn = true;
bool g_pointLightOn = true;
bool g_spotLightOn = true;

// One function for both the keys and the mouse, so they always do the same thing
static void pressButton(int button)
{
    // pressing 4 while already in perspective flips FPS <-> TPS
    if (button == VIEW_PERSPECTIVE && g_viewMode == VIEW_PERSPECTIVE)
        g_thirdPerson = !g_thirdPerson;

    g_viewMode = (ViewMode)button;
}

// Copied from Lab4Camera keyCallback
void keyCallback(GLFWwindow* window, int key, int /*scancode*/, int action, int /*mods*/)
{
    if (action != GLFW_PRESS) return;

    switch (key) {
    case GLFW_KEY_ESCAPE:
        glfwSetWindowShouldClose(window, true);
        break;
    case GLFW_KEY_1: pressButton(VIEW_TOP);         break;
    case GLFW_KEY_2: pressButton(VIEW_FRONT);       break;
    case GLFW_KEY_3: pressButton(VIEW_SIDE);        break;
    case GLFW_KEY_4: pressButton(VIEW_PERSPECTIVE); break;
    case GLFW_KEY_E:  g_interactRequested = true; break;
    case GLFW_KEY_F1: g_sceneRequest = 1;         break;
    case GLFW_KEY_F2: g_sceneRequest = 2;         break;
    case GLFW_KEY_H:  g_horror = !g_horror;       break;
    case GLFW_KEY_L:  g_lightLevel = (g_lightLevel + 1) % 4;  break;   // 0,1,2,3,0,...
    case GLFW_KEY_7:  g_dirLightOn = !g_dirLightOn;           break;
    case GLFW_KEY_8:  g_pointLightOn = !g_pointLightOn;       break;
    case GLFW_KEY_9:  g_spotLightOn = !g_spotLightOn;         break;
    }
}

// Like Lab 3 mouseButtonCallback + the cursor -> NDC lines from its loop
void mouseButtonCallback(GLFWwindow* window, int button, int action, int /*mods*/)
{
    if (button != GLFW_MOUSE_BUTTON_LEFT || action != GLFW_PRESS) return;

    double mouseX, mouseY;
    glfwGetCursorPos(window, &mouseX, &mouseY);
    int winW, winH;
    glfwGetWindowSize(window, &winW, &winH);

    float ndcX = (2.0f * (float)mouseX) / winW - 1.0f;
    float ndcY = 1.0f - (2.0f * (float)mouseY) / winH;   // screen y points down, NDC y points up

    int clicked = hudButtonAt(ndcX, ndcY);
    if (clicked != -1) pressButton(clicked);
}
