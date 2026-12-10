#pragma once

struct GLFWwindow;

// The 4 on-screen buttons, in order: key 1 = TOP ... key 4 = PERSPECTIVE
enum ViewMode { VIEW_TOP, VIEW_FRONT, VIEW_SIDE, VIEW_PERSPECTIVE };

extern ViewMode g_viewMode;     // which button is active
extern bool g_thirdPerson;      // inside PERSPECTIVE: false = FPS, true = TPS
extern bool g_interactRequested; // E was pressed; main.cpp handles it and sets it back to false
extern int  g_sceneRequest;      // 1 = F1, 2 = F2, 0 = nothing; main.cpp handles it
extern bool g_horror;            // H toggles
extern int  g_lightLevel;        // L cycles 0..3 -> brightness 100%, 60%, 30%, 150%
extern bool g_dirLightOn;        // 7 toggles the directional light (moon)
extern bool g_pointLightOn;      // 8 toggles the point light (bulb)
extern bool g_spotLightOn;       // 9 toggles the spotlight

void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
