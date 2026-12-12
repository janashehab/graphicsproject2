#include "Camera.h"
#include <glm/gtc/matrix_transform.hpp>  
#include <cmath>                          

Camera::Camera(glm::vec3 position, float yaw, float pitch)
    : Position(position), WorldUp(0.0f, 1.0f, 0.0f), Yaw(yaw), Pitch(pitch) {
    updateCameraVectors();          //mengher el call di front/Right/Up are garbage initially
}

glm::mat4 Camera::GetViewMatrix() const {
    if (useTarget)                                     // law true yb2a aim at target badal front
        return glm::lookAt(Position, Target, WorldUp);
    return glm::lookAt(Position, Position + Front, Up); // look along front aady
}

void Camera::ProcessKeyboard(Camera_Movement direction, float deltaTime) { //camera moves along frnt/right
float velocity = MovementSpeed * deltaTime;
    if (direction == FORWARD) Position += Front * velocity;
    if (direction == BACKWARD) Position -= Front * velocity;
    if (direction == LEFT)     Position -= Right * velocity;
    if (direction == RIGHT)   Position += Right * velocity;
}

void Camera::ProcessMouseMovement(float xoffset, float yoffset) {
    Yaw   += xoffset * MouseSensitivity;
    Pitch += yoffset * MouseSensitivity;
    if (Pitch > 89.0f)  Pitch = 89.0f;      
    if (Pitch < -89.0f) Pitch = -89.0f;
    updateCameraVectors();
}

        void Camera::ProcessMouseScroll(float yoffset) {
            Zoom -= yoffset;
            if (Zoom < 1.0f)  Zoom = 1.0f;
            if (Zoom > 45.0f) Zoom = 45.0f;
        }




void Camera::updateCameraVectors() {
    glm::vec3 front;
    front.x = cos(glm::radians(Yaw)) * cos(glm::radians(Pitch));
    front.y = sin(glm::radians(Pitch));
    front.z = sin(glm::radians(Yaw)) * cos(glm::radians(Pitch));
    Front = glm::normalize(front);
    Right = glm::normalize(glm::cross(Front, WorldUp));
    Up    = glm::normalize(glm::cross(Right, Front));
}
