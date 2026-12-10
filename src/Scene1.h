#pragma once

#include "Scene.h"
#include "Model.h"
#include "Ground.h"

#include <memory>

class RockingChair : public Interactable {
public:
    RockingChair(Model* chairModel);
    void animate(float t) override;
    void reset() override;
    void horrorIdle(float time) override;
    void draw(Shader& shader) override;

private:
    Model* model;              // Scene1 owns the model
    float angle = 0.0f;        // current tilt in degrees
    bool interacting = false;  // stops horror motion overriding E
};

class BackwardsClock : public Interactable {
public:
    BackwardsClock(Model* body, Model* minute, Model* hour);
    void animate(float t) override;
    void reset() override;
    void horrorIdle(float time) override;
    void draw(Shader& shader) override;

private:
    Model* body;
    Model* minuteHand;
    Model* hourHand;
    float minuteAngle = 0.0f;
    float hourAngle = 0.0f;
    bool interacting = false;
};

class FlickeringTV : public Interactable {
public:
    FlickeringTV(Model* body, Model* screen);
    void animate(float t) override;
    void reset() override;
    void horrorIdle(float time) override;
    void draw(Shader& shader) override;
private:
    Model* bodyModel;
    Model* screenModel;
    float screenGlow = 0.0f;   // 0 = off, 1 = bright
    bool interacting = false;
};

class SlidingCurtain : public Interactable {
public:
    SlidingCurtain(Model* curtainModel);
    void animate(float t) override;
    void reset() override;
    void horrorIdle(float time) override;
    void draw(Shader& shader) override;
private:
    Model* model;
    float offset = 0.0f;       // sideways slide in metres
    bool interacting = false;
};

class Scene1 : public Scene {
public:
    ~Scene1() override;
    void load() override;
    void update(float dt, float time, bool horror) override;
    void draw(Shader& shader) override;
    Bounds bounds() override;
    LightSetup lights() override;
    glm::vec3 spawnPoint() override;
    glm::vec3 sceneCenter() override;
    float sceneSize() override;

private:
    bool wasHorror = false;
    std::unique_ptr<Ground> floor;
    std::unique_ptr<Model> bed;   // empty until load() runs
    std::unique_ptr<Model> chair;
    std::unique_ptr<Model> curtain;
    std::unique_ptr<Model> clockBody;
    std::unique_ptr<Model> clockMinute;
    std::unique_ptr<Model> clockHour;
    std::unique_ptr<Model> table;
    std::unique_ptr<Model> bin;
    std::unique_ptr<Model> suitcase;
    std::unique_ptr<Model> tvBody;
    std::unique_ptr<Model> tvScreen;
    std::unique_ptr<Model> stool;
    std::unique_ptr<Model> walls;
};