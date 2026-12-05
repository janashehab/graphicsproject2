#include "Scene1.h"

#include <glm/gtc/matrix_transform.hpp>

void Scene1::load() {
    bed = std::make_unique<Model>("assets/scene1/bed/bed.obj");
    chair = std::make_unique<Model>("assets/scene1/rockingChair/rocking_chair.obj");
    curtain = std::make_unique<Model>("assets/scene1/curtain/hospital_curtain.obj");
    clock = std::make_unique<Model>("assets/scene1/clock/steampunk-style_clock.obj");
    table = std::make_unique<Model>("assets/scene1/bedsideTable/adjustable_bedside_table.obj");
    bin = std::make_unique<Model>("assets/scene1/rubbishBin/bin__trashcan.obj");
    suitcase = std::make_unique<Model>("assets/scene1/suitcase/old_suitcase (2).obj");
    tv = std::make_unique<Model>("assets/scene1/television/retro_television.obj");
    stool = std::make_unique<Model>("assets/scene1/stool/wooden_stool.obj");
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
    
    // rocking chair: right side, turned a little toward the middle
    glm::mat4 chairModel = glm::mat4(1.0f);
    chairModel = glm::translate(chairModel, glm::vec3(2.0f, 0.0f, -1.2f));
    chairModel = glm::rotate(chairModel, glm::radians(-45.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    chairModel = glm::scale(chairModel, glm::vec3(0.9f));   // about 1.1 m tall
    shader.setMat4("model", chairModel);
    chair->draw(shader);
    
    // privacy curtain: along the side of the bed
    glm::mat4 curtainModel = glm::mat4(1.0f);
    curtainModel = glm::translate(curtainModel, glm::vec3(-1.05f, 0.0f, -2.83f));
    curtainModel = glm::scale(curtainModel, glm::vec3(1.0f, 1.0f, 3.55f));  // stretch to bed length (2.1 m)
    shader.setMat4("model", curtainModel);
    curtain->draw(shader);

    
    // wall clock: high on the back wall
    glm::mat4 clockModel = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 2.2f, -2.94f));
    clockModel = glm::scale(clockModel, glm::vec3(5.0f));          // about 0.5 m wide
    shader.setMat4("model", clockModel);
    clock->draw(shader);

    // bedside table: left of the bed
    glm::mat4 tableModel = glm::translate(glm::mat4(1.0f), glm::vec3(-3.1f, 0.0f, -2.4f));
    tableModel = glm::scale(tableModel, glm::vec3(0.27f));         // about 1 m tall
    shader.setMat4("model", tableModel);
    table->draw(shader);

    // trash bin: back right corner (its origin is in its middle, so lift it)
    glm::mat4 binModel = glm::translate(glm::mat4(1.0f), glm::vec3(3.4f, 0.3f, 2.5f));    
    binModel = glm::scale(binModel, glm::vec3(0.3f));              // about 0.6 m tall
    shader.setMat4("model", binModel);
    bin->draw(shader);

    // suitcase: on the floor at the foot of the bed
    glm::mat4 suitcaseModel = glm::translate(glm::mat4(1.0f), glm::vec3(-1.92f, -0.05f, -0.4f));
    shader.setMat4("model", suitcaseModel);
    suitcase->draw(shader);
    
    // stool with the TV on top: change stoolSpot to move both together
    glm::vec3 stoolSpot(0.0f, 0.0f, 0.9f);

    // stool origin is in its middle, so lift it by half its height (0.3 m)
    glm::mat4 stoolModel = glm::translate(glm::mat4(1.0f), stoolSpot + glm::vec3(0.0f, 0.3f, 0.0f));
    stoolModel = glm::scale(stoolModel, glm::vec3(0.3f));      // 0.6 m tall
    shader.setMat4("model", stoolModel);
    stool->draw(shader);

    // TV sits on the seat, which is 0.6 m high
    glm::mat4 tvModel = glm::translate(glm::mat4(1.0f), stoolSpot + glm::vec3(0.0f, 0.601f, 0.0f));
    tvModel = glm::rotate(tvModel, glm::radians(180.0f), glm::vec3(0.0f, 1.0f, 0.0f));  // back faces the player
    tvModel = glm::scale(tvModel, glm::vec3(0.07f));
    shader.setMat4("model", tvModel);
    tv->draw(shader);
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