
#include "Scene2.h"
#include "Shader.h"
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>

// Wheelchair
MovingWheelchair::MovingWheelchair(Model* wheelchairModel) {
    model = wheelchairModel;
    // World coordinates: X and Z on the floor, Y is height.
    position = glm::vec3(-2.8f, 0.0f, 0.5f);
    // Maximum interaction distance and allowed angle from the player facing direction.
    range = 2.0f;
    maxAngleDeg = 45.0f;
    // Camera position and the point it looks at during interaction.
    camPos = glm::vec3(-0.8f, 1.4f, 0.5f);
    camTarget = glm::vec3(-2.8f, 0.6f, 0.5f);
    // Interaction animation lasts 4 seconds.
    duration = 4.0f;
}

void MovingWheelchair::animate(float t) {
    interacting = true;
    // Sine ranges from -1 to 1, so the offset is between -0.5 and 0.5 m.
    // PI gives one full cycle every 2 seconds; t is elapsed interaction time.
    offset = 0.5f * std::sin(t * 3.14159f); // move back and forth
}

void MovingWheelchair::reset() {
    interacting = false;
    offset = 0.0f;
}

void MovingWheelchair::horrorIdle(float time) {
    // Only animate automatically when E is not active.
    // time is the running game time, not the interaction timer.
    if (interacting == false) {
        offset = 0.2f * std::sin(time * 1.5f); // slow movement
    }
}

void MovingWheelchair::draw(Shader& shader) {
    // Keep the original position and apply the animated offset only to Z.
    glm::vec3 newPosition = position;
    newPosition.z = newPosition.z + offset;

    // Start from the identity matrix and move to the new position.
    // Fixed Y rotation faces the chair diagonally; GLM expects radians.
    // Scale 1 keeps the original size.
    glm::mat4 m = glm::translate(glm::mat4(1.0f), newPosition);
    m = glm::rotate(m, glm::radians(45.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    m = glm::scale(m, glm::vec3(1.0f));

    // M = T * R * S: vertices are scaled, rotated, then translated.
    // Send the model matrix to the vertex shader.
    shader.setMat4("model", m);
    // RGB multipliers darken the model without changing its texture.
    shader.setVec3("uTint", 0.65f, 0.65f, 0.65f);
    model->draw(shader);
    // Reset tint so the next model does not inherit this colour.
    shader.setVec3("uTint", 1.0f, 1.0f, 1.0f);
}


// Surgical lamp
RotatingSurgicalLamp::RotatingSurgicalLamp(Model* lampModel) {
    model = lampModel;
    position = glm::vec3(-1.5f, 0.0f, -1.8f);
    range = 3.0f;
    maxAngleDeg = 60.0f;
    camPos = glm::vec3(0.0f, 1.6f, 0.0f);
    camTarget = glm::vec3(-1.5f, 1.8f, -1.8f);
    duration = 4.0f;
}

void RotatingSurgicalLamp::animate(float t) {
    interacting = true;
    // Swing between -25 and +25 degrees.
    angle = 25.0f * std::sin(t * 3.14159f); // rotate the lamp
}

void RotatingSurgicalLamp::reset() {
    interacting = false;
    angle = 0.0f;
}

void RotatingSurgicalLamp::horrorIdle(float time) {
    if (interacting == false) {
        angle = 10.0f * std::sin(time * 1.5f); // slow rotation
    }
}

void RotatingSurgicalLamp::draw(Shader& shader) {
    glm::mat4 m = glm::translate(glm::mat4(1.0f), position);
    // Rotate the whole lamp around its local Z axis.
    m = glm::rotate(m, glm::radians(angle), glm::vec3(0.0f, 0.0f, 1.0f));
    m = glm::scale(m, glm::vec3(1.0f));

    shader.setMat4("model", m);
    shader.setVec3("uTint", 0.75f, 0.75f, 0.70f);
    model->draw(shader);
    shader.setVec3("uTint", 1.0f, 1.0f, 1.0f);
}


// Heart monitor
FlickeringHeartMonitor::FlickeringHeartMonitor(Model* monitorModel) {
    model = monitorModel;
    position = glm::vec3(2.8f, 0.0f, -2.8f);
    range = 2.0f;
    maxAngleDeg = 45.0f;
    camPos = glm::vec3(1.3f, 1.4f, -1.3f);
    camTarget = glm::vec3(2.8f, 1.0f, -2.8f);
    duration = 4.0f;
}

void FlickeringHeartMonitor::animate(float t) {
    interacting = true;
    // Use a repeating value to control when the monitor flashes.
    glow = std::sin(t * 4.0f);

    // keep glow positive or zero
    if (glow < 0.0f) {
        glow = 0.0f;
    }
}

void FlickeringHeartMonitor::reset() {
    interacting = false;
    glow = 0.0f;
}

void FlickeringHeartMonitor::horrorIdle(float time) {
    if (interacting == false) {
        // make the monitor flicker
        if (std::sin(time * 3.0f) > 0.7f) {
            glow = 1.0f;
        }
        else {
            glow = 0.0f;
        }
    }
}

void FlickeringHeartMonitor::draw(Shader& shader) {
    glm::mat4 m = glm::translate(glm::mat4(1.0f), position);
    m = glm::rotate(m, glm::radians(-45.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    m = glm::scale(m, glm::vec3(1.0f));

    shader.setMat4("model", m);

    // change the color
    // Switch the whole model between red and grey.
    // Tint is a multiplier, so red can be greater than 1.
    if (glow > 0.3f) {
        shader.setVec3("uTint", 3.0f, 0.05f, 0.05f);
    }
    else {
        shader.setVec3("uTint", 0.5f, 0.5f, 0.5f);
    }

    model->draw(shader);

    // reset color
    shader.setVec3("uTint", 1.0f, 1.0f, 1.0f);
}


// Oxygen tank
PulsingOxygenTank::PulsingOxygenTank(Model* tankModel) {
    model = tankModel;
    position = glm::vec3(3.0f, 0.0f, -1.5f);
    range = 2.0f;
    maxAngleDeg = 45.0f;
    camPos = glm::vec3(0.5f, 1.4f, -1.5f);
    camTarget = glm::vec3(3.0f, 0.9f, -1.5f);
    duration = 4.0f;
}

void PulsingOxygenTank::animate(float t) {
    interacting = true;
    // Original size is 1; sine changes it by up to 35% in either direction.
    scale = 1.0f + 0.35f * std::sin(t * 3.14159f); // change the size
}

void PulsingOxygenTank::reset() {
    interacting = false;
    scale = 1.0f;
}

void PulsingOxygenTank::horrorIdle(float time) {
    if (interacting == false) {
        scale = 1.0f + 0.15f * std::sin(time * 2.0f); // small size change
    }
}

void PulsingOxygenTank::draw(Shader& shader) {
    glm::mat4 m = glm::translate(glm::mat4(1.0f), position);
    // Uniform scaling: apply the same factor to X, Y and Z.
    m = glm::scale(m, glm::vec3(scale));

    shader.setMat4("model", m);
    shader.setVec3("uTint", 0.55f, 0.60f, 0.50f);
    model->draw(shader);
    shader.setVec3("uTint", 1.0f, 1.0f, 1.0f);
}


// Delete interactive objects
Scene2::~Scene2() {
    // These objects were created with new; the models use smart pointers.
    for (int i = 0; i < interactables.size(); i++) {
        delete interactables[i];
    }
}


void Scene2::load() {
    floor = std::make_unique<Ground>("assets/scene2/floor/operating_room_floor.obj");

    // load models
    operatingTable = std::make_unique<Model>("assets/scene2/operatingTable/operating-table.obj");
    medicalCabinet = std::make_unique<Model>("assets/scene2/medicalCabinet/medicine-cabinet.obj");
    ivStand = std::make_unique<Model>("assets/scene2/ivStand/iv-stand.obj");
    instrumentTrolley = std::make_unique<Model>("assets/scene2/instrumentTrolley/medical-cart.obj");
    wheelchair = std::make_unique<Model>("assets/scene2/wheelchair/wheelchair.obj");
    surgicalLamp = std::make_unique<Model>("assets/scene2/surgicalLamp/surgical-lamp.obj");
    heartMonitor = std::make_unique<Model>("assets/scene2/heartMonitor/patient-monitor.obj");
    oxygenTank = std::make_unique<Model>("assets/scene2/oxygenTank/oxygen-tank.obj");
    walls = std::make_unique<Model>("assets/scene2/walls/walls.obj");

    // add interactive objects
    // get() gives a pointer to the loaded model without transferring ownership.
    interactables.push_back(new MovingWheelchair(wheelchair.get()));
    interactables.push_back(new RotatingSurgicalLamp(surgicalLamp.get()));
    interactables.push_back(new FlickeringHeartMonitor(heartMonitor.get()));
    interactables.push_back(new PulsingOxygenTank(oxygenTank.get()));
}


// dt is part of the shared interface; this scene uses absolute time for horror.
void Scene2::update(float dt, float time, bool horror) {
    for (int i = 0; i < interactables.size(); i++) {
        if (horror == true) {
            interactables[i]->horrorIdle(time);
        }
        // Reset only when horror is switched off, not every normal frame.
        else if (wasHorror == true) {
            interactables[i]->reset(); // horror mode is off
        }
    }

    wasHorror = horror;
}


void Scene2::draw(Shader& shader) {
    // Place the floor slightly below Y = 0.
    const glm::mat4 floorModel = glm::translate(
        glm::mat4(1.0f), glm::vec3(0.0f, -0.002f, 0.0f));
    shader.setVec3("uTint", 1.0f, 1.0f, 1.0f);
    floor->draw(shader, floorModel);

    // walls
    // Walls already have their room coordinates in the OBJ file.
    shader.setMat4("model", glm::mat4(1.0f));
    shader.setVec3("uTint", 0.65f, 0.65f, 0.60f);
    walls->draw(shader);

    // operating table in the center
    glm::mat4 tableModel = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, 0.0f));
    tableModel = glm::rotate(tableModel, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    tableModel = glm::scale(tableModel, glm::vec3(1.0f));

    shader.setMat4("model", tableModel);
    shader.setVec3("uTint", 0.65f, 0.65f, 0.60f);
    operatingTable->draw(shader);

    // cabinet at the back left
    glm::mat4 cabinetModel = glm::translate(glm::mat4(1.0f), glm::vec3(-2.5f, 0.0f, -3.3f));
    cabinetModel = glm::scale(cabinetModel, glm::vec3(1.0f));

    shader.setMat4("model", cabinetModel);
    shader.setVec3("uTint", 0.45f, 0.48f, 0.40f);
    medicalCabinet->draw(shader);

    // IV stand on the right
    glm::mat4 ivModel = glm::translate(glm::mat4(1.0f), glm::vec3(1.5f, 0.0f, 0.5f));
    ivModel = glm::scale(ivModel, glm::vec3(1.0f));

    shader.setMat4("model", ivModel);
    shader.setVec3("uTint", 0.70f, 0.70f, 0.65f);
    ivStand->draw(shader);

    // trolley on the left
    glm::mat4 trolleyModel = glm::translate(glm::mat4(1.0f), glm::vec3(-2.8f, 0.0f, -1.0f));
    trolleyModel = glm::rotate(trolleyModel, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    trolleyModel = glm::scale(trolleyModel, glm::vec3(1.0f));

    shader.setMat4("model", trolleyModel);
    shader.setVec3("uTint", 0.45f, 0.48f, 0.40f);
    instrumentTrolley->draw(shader);

    // reset color
    shader.setVec3("uTint", 1.0f, 1.0f, 1.0f);

    // draw interactive objects
    for (int i = 0; i < interactables.size(); i++) {
        // Each object runs its own overridden draw function.
        interactables[i]->draw(shader);
    }
}


// Room boundaries
Bounds Scene2::bounds() {
    // Leave a 0.3 m margin inside the walls at X/Z = +/-4.
    Bounds roomBounds;
    roomBounds.minX = -3.7f;
    roomBounds.maxX = 3.7f;
    roomBounds.minZ = -3.7f;
    roomBounds.maxZ = 3.7f;

    return roomBounds;
}


LightSetup Scene2::lights() {
    // Configure scene lights; the shared shader calculates the lighting.
    LightSetup l{};

    // directional light
    // Parallel rays, no fixed position. Normalize to a unit direction.
    l.dirDir = glm::normalize(glm::vec3(-0.3f, -1.0f, -0.4f));
    l.dirColor = glm::vec3(0.4f, 0.5f, 0.6f);

    // point light
    // Light emits in all directions from a position near the ceiling.
    l.pointPos = glm::vec3(-2.0f, 2.7f, -2.0f);
    l.pointColor = glm::vec3(0.7f, 0.8f, 0.7f);

    // spotlight above the table
    l.spotPos = glm::vec3(0.0f, 2.8f, 0.0f);
    // Negative Y points straight down at the operating table.
    l.spotDir = glm::vec3(0.0f, -1.0f, 0.0f);
    l.spotColor = glm::vec3(1.0f, 1.0f, 0.9f);
    // Full cone intensity inside 25 degrees, fading to zero at 35 degrees.
    l.spotCutoff = 25.0f;
    l.spotOuter = 35.0f;

    return l;
}


// Player starting position
glm::vec3 Scene2::spawnPoint() {
    return glm::vec3(0.0f, 0.0f, 2.4f);   // not 3.6: against the wall there is no room for the third-person camera
}


// Center of the room
glm::vec3 Scene2::sceneCenter() {
    return glm::vec3(0.0f);
}


// Room size
float Scene2::sceneSize() {
    return 8.0f;
}


