#pragma once

struct GLFWwindow;


enum ViewMode { VIEW_TOP, VIEW_FRONT, VIEW_SIDE, VIEW_PERSPECTIVE };

extern ViewMode g_viewMode;     // which button is active
extern bool g_thirdPerson;      // FPS law false TPS law true
extern bool g_interactRequested; 
extern int  g_sceneRequest;      
extern bool g_horror;            
extern int  g_lightLevel;        
extern bool g_dirLightOn;        // 7 (moon)
extern bool g_pointLightOn;      // 8 (bulb)
extern bool g_spotLightOn;       // 9 spotlight

void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
