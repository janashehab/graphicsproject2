#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "Player.h"
#include <cmath>

Player::Player(glm::vec3 startPos)
{
    position = startPos;
    yaw = -90.0f;
    lookPitch = 0.0f;
}


glm::vec3 Player::forward() const //yaw formula bs y tefdal 0 aashan yemshy flat 
{float yawRad = glm::radians(yaw);
    return glm::normalize(glm::vec3(std::cos(yawRad), 0.0f, std::sin(yawRad)));
}

glm::vec3 Player::right() const       // cross prod maben forward w up
{
return glm::normalize(glm::cross(forward(), glm::vec3(0.0f, 1.0f, 0.0f)));
}


void Player::update(GLFWwindow* window, float deltaTime)
{
    float speed = PLAYER_SPEED * deltaTime;

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) position += forward() * speed;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) position -= forward() * speed;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) position += right() * speed;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) position -= right() * speed;

    float turn = PLAYER_TURN_SPEED * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)  yaw -= turn;
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) yaw += turn;
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)    lookPitch += turn;
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)  lookPitch -= turn;

    
    if (lookPitch > 60.0f) lookPitch = 60.0f;
    if (lookPitch < -60.0f) lookPitch = -60.0f;
}


void Player::clampToBounds(const Bounds& b) // stays gowa el room
{
    position.x = glm::clamp(position.x, b.minX, b.maxX);
    position.z = glm::clamp(position.z, b.minZ, b.maxZ);
}


