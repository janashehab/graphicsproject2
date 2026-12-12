// main.cpp (Member A): window, main loop, player, cameras, views, HUD, interaction,
// scene switching and horror shake. Every other member's code is called from here.
//
// Each frame:  time -> input requests -> move player -> update scene -> place camera
//              -> interaction camera -> horror shake -> draw scene + player -> HUD -> swap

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

// Keep the viewport and the aspect ratio correct when the window is resized
void framebufferSizeCallback(GLFWwindow* window, int width, int height) {
    g_screenWidth = width;
    g_screenHeight = height;
    glViewport(0, 0, width, height);
}

Camera camera;       // Lab 5 camera, used for the FPS look direction (yaw + pitch -> Front)
Player player;       // position, yaw, lookPitch; moved with WASD + arrows


// ---------- Interaction state (Step 10) ----------
// IDLE -> FLY_IN (camera glides to the object) -> ANIMATING -> FLY_OUT (glides back) -> IDLE
enum InteractState { IDLE, FLY_IN, ANIMATING, FLY_OUT };
static InteractState g_interactState = IDLE;
static Interactable* g_activeObject = nullptr;
static float g_interactTimer = 0.0f;
const float FLY_TIME = 0.8f;      // seconds to glide in / out

// Which object can the player use right now? The nearest one that is in range AND inside its viewing angle.
// Same test as the Lab 5 spotlight: dot(direction to point, facing direction) > cos(angle)
static Interactable* findInteractable(Scene* scene)
{
    Interactable* best = nullptr;
    float bestFacing = -1.0f;

    for (Interactable* obj : scene->interactables) {
        glm::vec3 toObj = obj->position - player.position;
        toObj.y = 0.0f;                                   // flat: looking up/down doesn't matter
        float dist = glm::length(toObj);
        if (dist > obj->range) continue;                  // too far

        float facing = 1.0f;                              // 1 = straight ahead
        if (dist > 0.001f) facing = glm::dot(glm::normalize(toObj), player.forward());
        if (facing < glm::cos(glm::radians(obj->maxAngleDeg))) continue;       // not looking at it

        if (facing > bestFacing) {                        // the one closest to the middle of the view
            bestFacing = facing;
            best = obj;
        }
    }
    return best;
}

// End an interaction: reset the object and go back to IDLE (also used when switching scenes)
static void cancelInteraction()
{
    if (g_activeObject) g_activeObject->reset();
    g_activeObject = nullptr;
    g_interactState = IDLE;
}


int main() {
    // Models load from "assets/...", which is relative to the folder the program runs in.
    // The exe runs from build/, so move to the project folder first (PROJECT_ROOT comes from CMakeLists.txt).
    std::error_code ec;
    std::filesystem::current_path(PROJECT_ROOT, ec);

    // ---------- Window + OpenGL 3.3 core (Step 1) ----------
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
    glfwSetKeyCallback(window, keyCallback);                 // single presses: Esc, E, 1-4, F1/F2, H, L, 7-9
    glfwSetMouseButtonCallback(window, mouseButtonCallback); // clicking the HUD buttons

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        printf("Failed to initialize OpenGL context\n");
        return -1;
    }
    // the real size in pixels: on a Mac Retina screen it is 2x the window size
    glfwGetFramebufferSize(window, &g_screenWidth, &g_screenHeight);
    glViewport(0, 0, g_screenWidth, g_screenHeight);
    glEnable(GL_DEPTH_TEST);

    // ---------- B's lighting shader (Lab 5 6_multiple_lights.cpp line 297) ----------
    Shader lighting(lightingVS, lightingFS);

    // ---------- Both scenes loaded once, so switching is instant (Step 11) ----------
    Scene1 scene1;
    Scene2 scene2;
    scene1.load();
    scene2.load();
    Scene* currentScene = &scene1;
    player.position = currentScene->spawnPoint();

    // ---------- Player model (Step 7, Lab 4 template line 95: load once, before the loop) ----------
    // Doctor character from Mixamo (Adobe, free to use), idle pose frozen in Blender
    Model doctor("assets/player/doctor/scene.gltf");
    const float DOCTOR_SCALE = 1.0f;       // the file is already in metres (1.77 m tall), feet at y = 0

    // ---------- HUD: the 4 view buttons (Step 9) ----------
    HUD hud;
    hud.init();

    // Load the audio files once before entering the game loop
    Audio audio;
    audio.init();

    const char* VIEW_NAMES[4] = { "TOP", "FRONT", "SIDE", "PERSPECTIVE" };
    float lastTitleUpdate = 0.0f;
    float lastFrame = (float)glfwGetTime();
    const float LIGHT_LEVELS[4] = { 1.0f, 0.6f, 0.3f, 1.5f };   // L cycles through these

    while (!glfwWindowShouldClose(window)) {
        // ---------- 0. time: everything that moves is multiplied by deltaTime ----------
        float currentFrame = (float)glfwGetTime();
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // ---------- 1. single-press requests from Input.cpp ----------
        if (g_sceneRequest != 0) {                                    // F1 / F2: switch scene

            // Stop interaction sounds before switching scenes
            audio.stopInteraction();

            cancelInteraction();
            currentScene = (g_sceneRequest == 1) ? (Scene*)&scene1 : (Scene*)&scene2;
            player.position = currentScene->spawnPoint();
            g_sceneRequest = 0;

            // Play scene transition sound
            audio.playTransition();
        }

        if (g_interactRequested) {                                    // E: try to interact
            g_interactRequested = false;
            if (g_interactState == IDLE) {
                Interactable* obj = findInteractable(currentScene);
                if (obj) {                                            // none in range/angle -> nothing happens
                    g_activeObject = obj;
                    g_interactState = FLY_IN;
                    g_interactTimer = 0.0f;
                }
            }
        }

        // ---------- 2. move the player (locked during an interaction), keep them inside the room ----------
        Bounds bounds = currentScene->bounds();
        bool hasBounds = bounds.maxX > bounds.minX; // an empty scene returns all zeros

        // Save position before movement
        glm::vec3 oldPosition = player.position;

        if (g_interactState == IDLE)
        {
            player.update(window, deltaTime);
            if (hasBounds)
                player.clampToBounds(bounds);
        }

        // Compare positions after clamping so walking against a wall does not play footsteps
        bool moving = glm::length(player.position - oldPosition) > 0.0001f;

        // Update footsteps and switch music depending on horror mode
        audio.update(deltaTime, moving, g_horror);

        // ---------- 3. scene update (C/D: horror idle animations) ----------
        currentScene->update(deltaTime, currentFrame, g_horror);

        // ---------- 4. normal camera for the current view (Steps 6 + 8) ----------
        float aspect = (g_screenHeight > 0) ? (float)g_screenWidth / (float)g_screenHeight : 1.0f;
        glm::vec3 sceneCenter = currentScene->sceneCenter();
        float sceneSize = currentScene->sceneSize();
        if (sceneSize <= 0.0f) sceneSize = 10.0f;                     // an empty scene returns 0

        // an interaction always uses the perspective camera, even if E was pressed in Top/Front/Side
        bool perspective = (g_viewMode == VIEW_PERSPECTIVE) || (g_interactState != IDLE);

        glm::vec3 eye, target;
        glm::vec3 up(0.0f, 1.0f, 0.0f);

        if (perspective) {
            if (!g_thirdPerson) {
                // FPS: the camera is the player's eyes, looking where they look (yaw + lookPitch)
                camera.Position = player.position + glm::vec3(0.0f, 1.6f, 0.0f);
                camera.Yaw = player.yaw;
                camera.Pitch = player.lookPitch;
                camera.updateCameraVectors();
                eye = camera.Position;
                target = camera.Position + camera.Front;
            } else {
                // TPS: behind, above and a bit to the right, looking at the shoulders
                // If a wall is behind the player, come closer and go higher instead of sliding sideways.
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
            // TOP / FRONT / SIDE: camera 30 m away, looking at the centre of the room
            target = sceneCenter;
            if (g_viewMode == VIEW_TOP) {
                eye = target + glm::vec3(0.0f, 30.0f, 0.0f);
                up = glm::vec3(0.0f, 0.0f, -1.0f);                   // looking straight down: up can't be +Y
            } else if (g_viewMode == VIEW_FRONT) {
                target += glm::vec3(0.0f, 1.5f, 0.0f);               // middle of the walls' height
                eye = target + glm::vec3(0.0f, 0.0f, 30.0f);
            } else {
                target += glm::vec3(0.0f, 1.5f, 0.0f);
                eye = target + glm::vec3(30.0f, 0.0f, 0.0f);
            }
        }

        // ---------- 5. interaction camera: FLY_IN -> ANIMATING -> FLY_OUT (Step 10) ----------
        if (g_interactState == FLY_IN) {
            g_interactTimer += deltaTime;
            float k = glm::smoothstep(0.0f, FLY_TIME, g_interactTimer);   // 0 -> 1, slow start and stop
            glm::vec3 dirFrom = glm::normalize(target - eye);
            glm::vec3 dirTo = glm::normalize(g_activeObject->camTarget - g_activeObject->camPos);
            eye = glm::mix(eye, g_activeObject->camPos, k);               // Lab 3 mix(), on vec3
            target = eye + glm::mix(dirFrom, dirTo, k);                   // turn smoothly

            if (g_interactTimer >= FLY_TIME)
            {
                g_interactState = ANIMATING;
                g_interactTimer = 0.0f;

                // Start the object sound when the camera reaches it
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
                    // Default sound for the other interactive objects
                    audio.playCreaking();
                }
            }
        }
        else if (g_interactState == ANIMATING) {
            g_interactTimer += deltaTime;
            g_activeObject->animate(g_interactTimer);                // C/D's animation
            eye = g_activeObject->camPos;
            target = g_activeObject->camTarget;

            if (g_interactTimer >= g_activeObject->duration)
            {
                // Stop sound when the animation finishes
                audio.stopInteraction();

                g_interactState = FLY_OUT;
                g_interactTimer = 0.0f;
            }
        }
        else if (g_interactState == FLY_OUT) {
            g_interactTimer += deltaTime;
            float k = glm::smoothstep(0.0f, FLY_TIME, g_interactTimer);   // 0 -> 1, back to the normal camera
            glm::vec3 dirFrom = glm::normalize(g_activeObject->camTarget - g_activeObject->camPos);
            glm::vec3 dirTo = glm::normalize(target - eye);
            eye = glm::mix(g_activeObject->camPos, eye, k);
            target = eye + glm::mix(dirFrom, dirTo, k);
            if (g_interactTimer >= FLY_TIME) cancelInteraction();     // reset() the object, back to IDLE
        }

        // ---------- 6. horror camera shake, added last so it works in every view (Step 12) ----------
        if (g_horror) {
            float t = currentFrame;
            glm::vec3 shake(std::sin(t * 13.0f) * 0.03f + std::sin(t * 29.0f) * 0.015f,   // Lab 2: sin(t)
                            std::sin(t * 17.0f + 1.0f) * 0.025f,
                            std::sin(t * 23.0f + 2.094f) * 0.02f);                        // out of step
            if (std::fmod(t, 6.0f) < 0.15f) shake *= 4.0f;          // a short jolt every 6 seconds
            if (!perspective) shake *= 4.0f;                         // far-away views need a bigger shake to see it
            eye += shake;
            target += shake * 0.5f;
        }

        // ---------- 7. view + projection ----------
        glm::mat4 view = glm::lookAt(eye, target, up);
        glm::mat4 projection;
        if (perspective) {
            projection = glm::perspective(glm::radians(45.0f), aspect, 0.1f, 100.0f);
        } else {
            // orthographic box around the whole room (+1 m margin), width x aspect so it doesn't stretch
            float half = sceneSize * 0.5f + 1.0f;
            // Front/Side: the near plane skips the wall closest to the camera (cutaway view).
            // The camera is 30 m from the centre, and the near wall is sceneSize/2 from the centre.
            float nearPlane = 0.1f;
            if (g_viewMode != VIEW_TOP) {
                nearPlane = 30.0f - sceneSize * 0.5f + 0.1f;
                half = glm::max((sceneSize * 0.5f + 0.5f) / aspect, 2.2f);   // fit the width: the walls are only 3 m tall
            }
            projection = glm::ortho(-half * aspect, half * aspect, -half, half, nearPlane, 100.0f);
        }

        // ---------- 8. draw ----------
        glClearColor(0.02f, 0.02f, 0.03f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // scene with B's lights (Lab 5 6_multiple_lights.cpp lines 407-408, 461-464)
        lighting.use();
        lighting.setMat4("projection", projection);
        lighting.setMat4("view", view);
        lighting.setVec3("viewPos", eye);
        // L / 7 / 8 / 9 from Input.cpp -> B's LightControls (Lights.h)
        LightControls controls;
        //every time we press L, we change the light level
        controls.intensity = LIGHT_LEVELS[g_lightLevel];
        controls.directionalEnabled = g_dirLightOn;
        controls.pointEnabled = g_pointLightOn;
        controls.spotEnabled = g_spotLightOn;
        //if we are in perspective view, we enable fog,also horror must be enabled
        controls.fogEnabled = perspective;
        applyLights(lighting, currentScene->lights(), currentFrame, g_horror, controls);

        currentScene->draw(lighting);

        // player: every view except FPS (in FPS you'd see the inside of the head)
        bool firstPerson = perspective && !g_thirdPerson;
        if (!firstPerson && g_interactState == IDLE) {   // hidden during an interaction, or the body blocks the camera
            // translate -> rotate -> scale (Lab4Camera 578-584). 90 - yaw turns a model that faces +Z toward forward()
            glm::mat4 doctorMatrix = glm::translate(glm::mat4(1.0f), player.position);
            doctorMatrix = glm::rotate(doctorMatrix, glm::radians(90.0f - player.yaw), glm::vec3(0.0f, 1.0f, 0.0f));
            doctorMatrix = glm::scale(doctorMatrix, glm::vec3(DOCTOR_SCALE));

            // Lab 4 template lines 116-123: setMat4("model"), then draw
            lighting.setMat4("model", doctorMatrix);
            doctor.draw(lighting);
        }

        // HUD last: 2D on top of everything
        hud.draw(g_viewMode);

        // button labels and state in the window title (Lab4Camera 602-611)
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

    // Release audio resources
    audio.cleanup();

    glfwTerminate();
    return 0;
}