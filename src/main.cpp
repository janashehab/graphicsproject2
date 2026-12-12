





#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cstdio>
#include <cmath>
#include <filesystem>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Camera.h"
#include "Player.h"
#include "Input.h"
#include "HUD.h"
#include "Shader.h"
#include "Lights.h"
#include "Scene1.h"
#include "Scene2.h"
#include "Audio.h"

int g_screenWidth = 1280;
int g_screenHeight = 720;


void framebufferSizeCallback(GLFWwindow* window, int width, int height) {
    g_screenWidth = width;
    g_screenHeight = height;
    glViewport(0, 0, width, height);
}

Camera camera;       
Player player;       




enum InteractState { IDLE, FLY_IN, ANIMATING, FLY_OUT };
static InteractState g_interactState = IDLE;
static Interactable* g_activeObject = nullptr;
static float g_interactTimer = 0.0f;
const float FLY_TIME = 0.8f;      // secs to glide in aw out



static Interactable* findInteractable(Scene* scene)
{
Interactable* best = nullptr;
    float bestFacing = -1.0f;

    for (Interactable* obj : scene->interactables) {
        glm::vec3 toObj = obj->position - player.position;
        toObj.y = 0.0f;                                   // y0 flatfa looking up/down doesn't matter
        float dist = glm::length(toObj);
        if (dist > obj->range) continue;                  // law b3eed

        float facing = 1.0f;                              
        if (dist > 0.001f) facing = glm::dot(glm::normalize(toObj), player.forward());
        if (facing < glm::cos(glm::radians(obj->maxAngleDeg))) continue;       // not looking at it

        if (facing > bestFacing) {                        // aktar wahda baseslaha directly
            bestFacing = facing;
            best = obj;
        }
    }
    return best;
}


static void cancelInteraction()
{
    if (g_activeObject) g_activeObject->reset();
    g_activeObject = nullptr;
    g_interactState = IDLE;
}


int main() {
    
    
    std::error_code ec;
    std::filesystem::current_path(PROJECT_ROOT, ec);

    
    if (!glfwInit()) {
        std::cerr << "Failed to init GLFW\n";
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(g_screenWidth, g_screenHeight, "Abandoned Hospital", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create window\n";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetKeyCallback(window, keyCallback);                     //single presses
    glfwSetMouseButtonCallback(window, mouseButtonCallback); //      clicking  HUD buttons

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        printf("Failed to initialize OpenGL context\n");
        return -1;
    }
    
    glfwGetFramebufferSize(window, &g_screenWidth, &g_screenHeight);
    glViewport(0, 0, g_screenWidth, g_screenHeight);
    glEnable(GL_DEPTH_TEST);

    
    Shader lighting(lightingVS, lightingFS);

    
    Scene1 scene1;
    Scene2 scene2;
    scene1.load();
    scene2.load();
    Scene* currentScene = &scene1;
    player.position = currentScene->spawnPoint();

    
    
    Model doctor("assets/player/doctor/scene.gltf");
    const float DOCTOR_SCALE = 1.0f;       

    
    HUD hud;
    hud.init();

    
    Audio audio;
    audio.init();

    const char* VIEW_NAMES[4] = { "TOP", "FRONT", "SIDE", "PERSPECTIVE" };
    float lastTitleUpdate = 0.0f;
    float lastFrame = (float)glfwGetTime();
    const float LIGHT_LEVELS[4] = { 1.0f, 0.6f, 0.3f, 1.5f };   

    while (!glfwWindowShouldClose(window)) {
        
        float currentFrame = (float)glfwGetTime();
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        
        if (g_sceneRequest != 0) {                                    

            
            audio.stopInteraction();

            cancelInteraction();
            currentScene = (g_sceneRequest == 1) ? (Scene*)&scene1 : (Scene*)&scene2;
            player.position = currentScene->spawnPoint();
            g_sceneRequest = 0;

            
            audio.playTransition();
        }

        if (g_interactRequested) {                                   
            g_interactRequested = false;
            if (g_interactState == IDLE) {
                Interactable* obj = findInteractable(currentScene);
                if (obj) {                                            
                    g_activeObject = obj;
                    g_interactState = FLY_IN;
                    g_interactTimer = 0.0f;
                }
            }
        }

        
        Bounds bounds = currentScene->bounds();
        bool hasBounds = bounds.maxX > bounds.minX; 

        
        glm::vec3 oldPosition = player.position;

        if (g_interactState == IDLE)
        {
            player.update(window, deltaTime);
            if (hasBounds)
                player.clampToBounds(bounds);
        }

        
        bool moving = glm::length(player.position - oldPosition) > 0.0001f;

        
        audio.update(deltaTime, moving, g_horror);

        
        currentScene->update(deltaTime, currentFrame, g_horror);

        
        float aspect = (g_screenHeight > 0) ? (float)g_screenWidth / (float)g_screenHeight : 1.0f;
        glm::vec3 sceneCenter = currentScene->sceneCenter();
        float sceneSize = currentScene->sceneSize();
        if (sceneSize <= 0.0f) sceneSize = 10.0f;                     

        
        bool perspective = (g_viewMode == VIEW_PERSPECTIVE) || (g_interactState != IDLE);

        glm::vec3 eye, target;
        glm::vec3 up(0.0f, 1.0f, 0.0f);

        if (perspective) {
            if (!g_thirdPerson) {
                
                camera.Position = player.position + glm::vec3(0.0f, 1.6f, 0.0f);
                camera.Yaw = player.yaw;
                camera.Pitch = player.lookPitch;
                camera.updateCameraVectors();
                eye = camera.Position;
                target = camera.Position + camera.Front;
            } else {
                
                
                float back = 2.5f;
                eye = player.position - player.forward() * back;
                while (hasBounds && back > 0.3f &&
                       (eye.x < bounds.minX || eye.x > bounds.maxX || eye.z < bounds.minZ || eye.z > bounds.maxZ)) {
                    back -= 0.05f;
                    eye = player.position - player.forward() * back;
                }
                eye += player.right() * 0.5f;
                eye.y = 2.0f + (2.5f - back) * 0.4f;
                target = player.position + player.forward() * (0.2f + back * 0.5f) + glm::vec3(0.0f, 1.3f, 0.0f);
                if (hasBounds) {
                    eye.x = glm::clamp(eye.x, bounds.minX, bounds.maxX);
                    eye.z = glm::clamp(eye.z, bounds.minZ, bounds.maxZ);
                }
            }
        } else {
            
            target = sceneCenter;
            if (g_viewMode == VIEW_TOP) {
                eye = target + glm::vec3(0.0f, 30.0f, 0.0f);
                up = glm::vec3(0.0f, 0.0f, -1.0f);                   
            } else if (g_viewMode == VIEW_FRONT) {
                target += glm::vec3(0.0f, 1.5f, 0.0f);               
                eye = target + glm::vec3(0.0f, 0.0f, 30.0f);
            } else {
                target += glm::vec3(0.0f, 1.5f, 0.0f);
                eye = target + glm::vec3(30.0f, 0.0f, 0.0f);
            }
        }

        
        if (g_interactState == FLY_IN) {
            g_interactTimer += deltaTime;
            float k = glm::smoothstep(0.0f, FLY_TIME, g_interactTimer);   
            glm::vec3 dirFrom = glm::normalize(target - eye);
            glm::vec3 dirTo = glm::normalize(g_activeObject->camTarget - g_activeObject->camPos);
            eye = glm::mix(eye, g_activeObject->camPos, k);               
            target = eye + glm::mix(dirFrom, dirTo, k);                   

            if (g_interactTimer >= FLY_TIME)
            {
                g_interactState = ANIMATING;
                g_interactTimer = 0.0f;

                
                if (dynamic_cast<FlickeringHeartMonitor*>(g_activeObject) != nullptr)
                {
                    audio.playMonitor();
                }
                else if (dynamic_cast<PulsingOxygenTank*>(g_activeObject) != nullptr)
                {
                    audio.playOxygen();
                }
                else if (dynamic_cast<BackwardsClock*>(g_activeObject) != nullptr)
                {
                    audio.playClock();
                }
                else if (dynamic_cast<FlickeringTV*>(g_activeObject) != nullptr)
                {
                    audio.playTV();
                }
                else
                {
                    
                    audio.playCreaking();
                }
            }
        }
        else if (g_interactState == ANIMATING) {
            g_interactTimer += deltaTime;
            g_activeObject->animate(g_interactTimer);                
            eye = g_activeObject->camPos;
            target = g_activeObject->camTarget;

            if (g_interactTimer >= g_activeObject->duration)
            {
               
                audio.stopInteraction();

                g_interactState = FLY_OUT;
                g_interactTimer = 0.0f;
            }
        }
        else if (g_interactState == FLY_OUT) {
            g_interactTimer += deltaTime;
            float k = glm::smoothstep(0.0f, FLY_TIME, g_interactTimer);   
            glm::vec3 dirFrom = glm::normalize(g_activeObject->camTarget - g_activeObject->camPos);
            glm::vec3 dirTo = glm::normalize(target - eye);
            eye = glm::mix(g_activeObject->camPos, eye, k);
            target = eye + glm::mix(dirFrom, dirTo, k);
            if (g_interactTimer >= FLY_TIME) cancelInteraction();     
        }

        
        if (g_horror) {
            float t = currentFrame;
            glm::vec3 shake(std::sin(t * 13.0f) * 0.03f + std::sin(t * 29.0f) * 0.015f,   
                            std::sin(t * 17.0f + 1.0f) * 0.025f,
                            std::sin(t * 23.0f + 2.094f) * 0.02f);                        
            if (std::fmod(t, 6.0f) < 0.15f) shake *= 4.0f;         
            if (!perspective) shake *= 4.0f;                         
            eye += shake;
            target += shake * 0.5f;
        }

        
        glm::mat4 view = glm::lookAt(eye, target, up);
        glm::mat4 projection;
        if (perspective) {
            projection = glm::perspective(glm::radians(45.0f), aspect, 0.1f, 100.0f);
        } else {
            
            float half = sceneSize * 0.5f + 1.0f;
            
            
            float nearPlane = 0.1f;
            if (g_viewMode != VIEW_TOP) {
                nearPlane = 30.0f - sceneSize * 0.5f + 0.1f;
                half = glm::max((sceneSize * 0.5f + 0.5f) / aspect, 2.2f);   
            }
            projection = glm::ortho(-half * aspect, half * aspect, -half, half, nearPlane, 100.0f);
        }

        
        glClearColor(0.02f, 0.02f, 0.03f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        
        lighting.use();
        lighting.setMat4("projection", projection);
        lighting.setMat4("view", view);
        lighting.setVec3("viewPos", eye);
        
        LightControls controls;
        
        controls.intensity = LIGHT_LEVELS[g_lightLevel];
        controls.directionalEnabled = g_dirLightOn;
        controls.pointEnabled = g_pointLightOn;
        controls.spotEnabled = g_spotLightOn;
        
        controls.fogEnabled = perspective;
        applyLights(lighting, currentScene->lights(), currentFrame, g_horror, controls);

        currentScene->draw(lighting);

        
        bool firstPerson = perspective && !g_thirdPerson;
        if (!firstPerson && g_interactState == IDLE) {  
            
            glm::mat4 doctorMatrix = glm::translate(glm::mat4(1.0f), player.position);
            doctorMatrix = glm::rotate(doctorMatrix, glm::radians(90.0f - player.yaw), glm::vec3(0.0f, 1.0f, 0.0f));
            doctorMatrix = glm::scale(doctorMatrix, glm::vec3(DOCTOR_SCALE));

            
            lighting.setMat4("model", doctorMatrix);
            doctor.draw(lighting);
        }

        
        hud.draw(g_viewMode);

        
        if (currentFrame - lastTitleUpdate > 0.25f) {
            char title[256];
            std::snprintf(title, sizeof(title),
                "Abandoned Hospital | Scene %d | View: %s%s%s | Light %d%% [%s%s%s] | 1-4 views | E use | F1/F2 | H | L 7 8 9 lights",
                currentScene == &scene1 ? 1 : 2,
                VIEW_NAMES[g_viewMode],
                g_viewMode == VIEW_PERSPECTIVE ? (g_thirdPerson ? " (TPS)" : " (FPS)") : "",
                g_horror ? " | HORROR" : "",
                (int)(LIGHT_LEVELS[g_lightLevel] * 100.0f),
                g_dirLightOn ? "D" : "-",
                g_pointLightOn ? "P" : "-",
                g_spotLightOn ? "S" : "-");

            glfwSetWindowTitle(window, title);
            lastTitleUpdate = currentFrame;
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    
    audio.cleanup();

    glfwTerminate();
    return 0;
}