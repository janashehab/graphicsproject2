#include "Scene1.h"
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>

RockingChair::RockingChair(Model* chairModel) : model(chairModel) {
    position = glm::vec3(2.0f, 0.0f, -1.2f);
    range = 1.8f; //where player must stand to interact
    maxAngleDeg = 40.0f; //where player must look to interact
    camPos = glm::vec3(0.3f, 1.4f, 0.5f); //where camera is
    camTarget = glm::vec3(2.0f, 0.75f, -1.2f); //where camera looks
    duration = 4.0f;
}

void RockingChair::animate(float t) { // called every frame while the player's interaction is playing
    interacting = true;
    angle = 10.0f * std::sin(t * 4.0f); // swings between -10 and 10
}

void RockingChair::reset() { // called when the interaction ends: puts the chair back to normal.
    interacting = false;
    angle = 0.0f;
}

void RockingChair::horrorIdle(float time) { // called every frame while horror mode is ON: the chair rocks by itself.
    if (!interacting) angle = 5.0f * std::sin(time * 1.5f); // smaller, slower
}

void RockingChair::draw(Shader& shader) { //draws the object in its current state -translate first, then rotate, then scale
    glm::mat4 m = glm::translate(glm::mat4(1.0f), position);
    m = glm::rotate(m, glm::radians(-45.0f), glm::vec3(0.0f, 1.0f, 0.0f));  // face the TV
    m = glm::rotate(m, glm::radians(angle), glm::vec3(1.0f, 0.0f, 0.0f));   // takes the matrix m and adds a rotation to it.
    m = glm::scale(m, glm::vec3(0.9f));
    shader.setMat4("model", m); //sends matrix to shader
    model->draw(shader);
}

Scene1::~Scene1() { //runs automatically when the scene is destroyed
    for (Interactable* item : interactables) delete item;
}

BackwardsClock::BackwardsClock(Model* b, Model* m, Model* h)
    : body(b), minuteHand(m), hourHand(h) {
    position = glm::vec3(0.0f, 2.2f, -3.94f);
    range = 2.8f;
    maxAngleDeg = 40.0f;
    camPos = glm::vec3(0.0f, 2.2f, -2.9f);
    camTarget = position;
    duration = 4.0f;
}

// positive angle around z = anticlockwise = backwards
void BackwardsClock::animate(float t) {
    interacting = true;
    minuteAngle = 1440.0f * t;    // 4 turns per second
    hourAngle = 720.0f * t;       // 2 turns per second
}

void BackwardsClock::reset() {
    interacting = false;
    minuteAngle = 0.0f;
    hourAngle = 0.0f;
}

void BackwardsClock::horrorIdle(float time) {
    if (interacting) return;
    minuteAngle = 30.0f * time;   // slow and creepy
    hourAngle = 2.5f * time;
}

void BackwardsClock::draw(Shader& shader) {
    glm::mat4 base = glm::translate(glm::mat4(1.0f), position);
    base = glm::scale(base, glm::vec3(5.0f));
    //base matrix used for all clock parts, sets the poition and scales it
    shader.setMat4("model", base);
    body->draw(shader); //draws the clock body

    glm::vec3 axis(0.0f, 0.0f, 1.0f); //axis the hands will rotate about
    shader.setMat4("model", glm::rotate(base, glm::radians(minuteAngle), axis)); 
    minuteHand->draw(shader); //set and draws the minute hand matrix by adding its rotation too
    shader.setMat4("model", glm::rotate(base, glm::radians(hourAngle), axis));
    hourHand->draw(shader); //sets and draws the hour hands matrix by addibg its rotation too
}

// random-looking number between 0 and 1 that changes 30 times a second
static float tvStatic(float t) {
    float h = std::sin(std::floor(t * 30.0f) * 12.9898f) * 43758.5453f;
    return h - std::floor(h); // keep only the digits after the decimal point (0 to 1)
}

FlickeringTV::FlickeringTV(Model* body, Model* screen) : bodyModel(body), screenModel(screen) {
    position = glm::vec3(0.0f, 0.6f, 0.9f); // on top of the stool
    range = 2.2f;
    maxAngleDeg = 45.0f;
    camPos = glm::vec3(0.0f, 1.0f, -0.4f); 
    camTarget = glm::vec3(0.0f, 0.85f, 0.9f);
    duration = 4.0f;
}

void FlickeringTV::animate(float t) {
    interacting = true;
    screenGlow = tvStatic(t);
}

void FlickeringTV::reset() {
    interacting = false;
    screenGlow = 0.0f;
}

void FlickeringTV::horrorIdle(float time) {
    if (interacting) return;
    float n = std::sin(time * 0.7f) * std::sin(time * 1.9f); //n = a slowly wandering number between -1 and 1; decided when flickering is allowed
    screenGlow = (n > 0.3f) ? tvStatic(time) : 0.0f;   // bursts of static, otherwise dark; only allowed to flicker when n>0.3
}

void FlickeringTV::draw(Shader& shader) { // Draws the TV: the body normally, the screen with a brightness tint.
    glm::mat4 m = glm::translate(glm::mat4(1.0f), position + glm::vec3(0.0f, 0.001f, 0.0f));
    m = glm::rotate(m, glm::radians(180.0f), glm::vec3(0.0f, 1.0f, 0.0f));   // screen faces the back of the room
    m = glm::scale(m, glm::vec3(0.07f));
    shader.setMat4("model", m);
    shader.setVec3("uTint", 1.0f, 1.0f, 1.0f); // body colour stays normal
    bodyModel->draw(shader);

    // the screen is dark grey, so a tint above 1 makes it glow, so use 0.5 to 4.5 to immitate static
    float g = 0.5f + screenGlow * 4.0f;
    shader.setVec3("uTint", g, g, g);
    glm::mat4 screenM = glm::translate(m, glm::vec3(0.0f, 0.0f, 0.1f)); // moved just in front of the glass so that the glass doesnt hide it
    shader.setMat4("model", screenM);
    screenModel->draw(shader);
    shader.setVec3("uTint", 1.0f, 1.0f, 1.0f); //resets the tint
}

SlidingCurtain::SlidingCurtain(Model* curtainModel) : model(curtainModel) {
    position = glm::vec3(-1.05f, 0.0f, -3.83f);
    range = 2.8f;
    maxAngleDeg = 50.0f;
    camPos = glm::vec3(2.0f, 1.5f, -2.9f);
    camTarget = glm::vec3(-1.05f, 0.9f, -2.9f);
    duration = 4.0f;
}

void SlidingCurtain::animate(float t) {
    interacting = true;
    offset = 0.4f * (1.0f - std::cos(3.14159f * t));   // out and back twice, ends at 0 (cos(3.14159f * 4) = 1)
}

void SlidingCurtain::reset() {
    interacting = false;
    offset = 0.0f;
}

void SlidingCurtain::horrorIdle(float time) {
    if (!interacting) offset = 0.15f * std::sin(time * 0.8f) + 0.15f;
}

void SlidingCurtain::draw(Shader& shader) {
    glm::mat4 m = glm::translate(glm::mat4(1.0f), position + glm::vec3(offset, 0.0f, 0.0f));

    m = glm::scale(m, glm::vec3(1.0f, 1.0f, 3.55f));
    shader.setMat4("model", m);
    model->draw(shader);
}

void Scene1::load() {
    //load the 3d models
    floor = std::make_unique<Ground>("assets/models/ground/hospital_marble/hospital_marble.obj");
    bed = std::make_unique<Model>("assets/scene1/bed/bed.obj");
    chair = std::make_unique<Model>("assets/scene1/rockingChair/rocking_chair.obj");
    curtain = std::make_unique<Model>("assets/scene1/curtain/hospital_curtain.obj");
    clockBody = std::make_unique<Model>("assets/scene1/clock/clock_body.obj");
    clockMinute = std::make_unique<Model>("assets/scene1/clock/clock_minute.obj");
    clockHour = std::make_unique<Model>("assets/scene1/clock/clock_hour.obj");
    table = std::make_unique<Model>("assets/scene1/bedsideTable/adjustable_bedside_table.obj");
    bin = std::make_unique<Model>("assets/scene1/rubbishBin/bin__trashcan.obj");
    suitcase = std::make_unique<Model>("assets/scene1/suitcase/old_suitcase (2).obj");
    tvBody = std::make_unique<Model>("assets/scene1/television/tv_body.obj");
    tvScreen = std::make_unique<Model>("assets/scene1/television/tv_screen.obj");    stool = std::make_unique<Model>("assets/scene1/stool/wooden_stool.obj");
    walls = std::make_unique<Model>("assets/scene1/walls/walls.obj");
    interactables.push_back(new RockingChair(chair.get())); //create the four interactive objects
    interactables.push_back(new BackwardsClock(clockBody.get(), clockMinute.get(), clockHour.get()));
    interactables.push_back(new FlickeringTV(tvBody.get(), tvScreen.get()));
    interactables.push_back(new SlidingCurtain(curtain.get()));
}

void Scene1::update(float, float time, bool horror) {
    for (Interactable* item : interactables) {
        if (horror) item->horrorIdle(time);
        else if (wasHorror) item->reset();   // horror was just switched off 
    }
    wasHorror = horror; //set wasHorror to horror's current value to use to compare in next call
}

void Scene1::draw(Shader& shader) {
    glm::mat4 floorModel = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, -0.003223743f, 0.0f));
    floorModel = glm::scale(floorModel, glm::vec3(1.6f, 1.0f, 1.6f));
    shader.setVec3("uTint", 1.0f, 1.0f, 1.0f);
    floor->draw(shader, floorModel);

    glm::mat4 model = glm::mat4(1.0f);
    shader.setMat4("model", model);
    walls->draw(shader);

    // where the bed goes: left side, near the back wall
    glm::mat4 bedModel = glm::translate(glm::mat4(1.0f), glm::vec3(-2.0f, 0.0f, -2.9f));
    // turn it 90 degrees so its length runs front to back
    bedModel = glm::rotate(bedModel, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    shader.setMat4("model", bedModel);
    bed->draw(shader);
    
    for (Interactable* item : interactables) item->draw(shader);
    
    // bedside table: left of the bed
    glm::mat4 tableModel = glm::translate(glm::mat4(1.0f), glm::vec3(-3.1f, 0.0f, -3.4f));
    tableModel = glm::scale(tableModel, glm::vec3(0.27f));
    shader.setMat4("model", tableModel);
    table->draw(shader);

    // trash bin: back right corner (its origin is in its middle, so lift it)
    glm::mat4 binModel = glm::translate(glm::mat4(1.0f), glm::vec3(3.4f, 0.3f, 3.5f));    
    binModel = glm::scale(binModel, glm::vec3(0.3f));
    shader.setMat4("model", binModel);
    bin->draw(shader);

    // suitcase: on the floor at the foot of the bed
    glm::mat4 suitcaseModel = glm::translate(glm::mat4(1.0f), glm::vec3(-1.92f, -0.05f, -1.65f));   
    shader.setMat4("model", suitcaseModel);
    suitcase->draw(shader);
    
    // stool with the TV on top: change stoolSpot to move both together
    glm::vec3 stoolSpot(0.0f, 0.0f, 0.9f);

    // stool origin is in its middle, so lift it by half its height (0.3 m)
    glm::mat4 stoolModel = glm::translate(glm::mat4(1.0f), stoolSpot + glm::vec3(0.0f, 0.3f, 0.0f));
    stoolModel = glm::scale(stoolModel, glm::vec3(0.3f));
    shader.setMat4("model", stoolModel);
    stool->draw(shader);
}

Bounds Scene1::bounds() {
    return { -3.7f, 3.7f, -3.7f, 3.7f };   // minX, maxX, minZ, maxZ
}
LightSetup Scene1::lights() {
    LightSetup l;

    // 1. Directional: cold moonlight, as if through a window. It points down and across the room.
    l.dirDir = glm::normalize(glm::vec3(-0.3f, -1.0f, -0.4f));
    l.dirColor = glm::vec3(0.5f, 0.6f, 0.9f);

    // 2. Point: a weak warm bulb hanging over the bed
    l.pointPos = glm::vec3(-2.0f, 2.5f, -2.0f);
    l.pointColor = glm::vec3(1.0f, 0.7f, 0.4f);

    // 3. Spot: from the ceiling, aimed down at the rocking chair
    l.spotPos = glm::vec3(2.0f, 2.8f, 0.2f); //light position
    glm::vec3 chairSpot(2.0f, 0.5f, -1.2f); //where light is aimed
    l.spotDir = glm::normalize(chairSpot - l.spotPos);
    l.spotColor = glm::vec3(1.0f, 1.0f, 1.0f);
    l.spotCutoff = 20.0f; // degrees, the bright inner cone
    l.spotOuter = 30.0f;  // degrees, beyond thirty = no light

    return l;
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
