#include "Scene1.h"

#include <glm/gtc/matrix_transform.hpp>

void Scene1::load() {
    bed = std::make_unique<Model>("assets/scene1/bed/bed.obj");
}

void Scene1::update(float, float, bool) {
}

void Scene1::draw(Shader& shader) {
    glm::mat4 model = glm::mat4(1.0f);
    // where the bed goes: left side, near the back wall
    model = glm::translate(model, glm::vec3(-2.0f, 0.0f, -1.9f));
    // turn it 90 degrees so its length runs front to back
    model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    shader.setMat4("model", model);
    bed->draw(shader);
}

Bounds Scene1::bounds() {
    return { -3.7f, 3.7f, -2.7f, 2.7f };   // minX, maxX, minZ, maxZ
}

LightSetup Scene1::lights() {
    return {};
}

glm::vec3 Scene1::spawnPoint() {
    return glm::vec3(0.0f, 0.0f, 2.0f);
}


glm::vec3 Scene1::sceneCenter() {
    return glm::vec3(0.0f);
}

float Scene1::sceneSize() {
    return 8.0f;
}