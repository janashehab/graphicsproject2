#pragma once

#include <glm/glm.hpp>
#include "Scene.h"        

struct GLFWwindow;                

const float PLAYER_SPEED = 2.5f;          // m per sec lel walking
const float PLAYER_TURN_SPEED = 90.0f;    // deg per sec

class Player {
public:
    glm::vec3 position;      // feet aand y = 0
    float yaw;               // player bases fen
    float lookPitch;         // up/down cam btestakhdemha

    Player(glm::vec3 startPos = glm::vec3(0.0f, 0.0f, 0.0f));

    glm::vec3 forward() const;   
    glm::vec3 right() const;

    void update(GLFWwindow* window, float deltaTime);   
    void clampToBounds(const Bounds& b);                
};
