#pragma once

#include <glm/glm.hpp>
#include "Scene.h"        // for the Bounds struct (minX, maxX, minZ, maxZ)

struct GLFWwindow;                 // tells the compiler this type exists (the real one is in glfw3.h)

const float PLAYER_SPEED = 2.5f;          // metres per second (walking)
const float PLAYER_TURN_SPEED = 90.0f;    // degrees per second, same as Lab4 ARROW_TURN_SPEED

class Player {
public:
    glm::vec3 position;      // the feet, y = 0
    float yaw;               // which way the player faces (-90 = looking down -Z, like the lab camera)
    float lookPitch;         // up/down, only the camera uses this

    Player(glm::vec3 startPos = glm::vec3(0.0f, 0.0f, 0.0f));

    glm::vec3 forward() const;   // flat: yaw only, y = 0
    glm::vec3 right() const;

    void update(GLFWwindow* window, float deltaTime);   // WASD + arrows, all * deltaTime
    void clampToBounds(const Bounds& b);                // keep the player inside the room
};
