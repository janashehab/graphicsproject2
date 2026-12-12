#pragma once

#include "Scene.h"
#include "Model.h"
#include "Ground.h"

#include <memory>

// All four objects inherit the same interaction functions from Interactable.
class MovingWheelchair : public Interactable {
public:
    MovingWheelchair(Model* wheelchairModel);
    //t is the elapsed interaction time
    //time in horrorIdle is the game time

    void animate(float t) override;
    void reset() override;
    void horrorIdle(float time) override;
    void draw(Shader& shader) override;

private:
    Model* model;              //Scene2 owns the model
    float offset = 0.0f;       //movement distance in metres
    bool interacting = false; //prevents horror motion from overriding E
};

class RotatingSurgicalLamp : public Interactable {
public:
    RotatingSurgicalLamp(Model* lampModel);
    void animate(float t) override;
    void reset() override;
    void horrorIdle(float time) override;
    void draw(Shader& shader) override;

private:
    Model* model;
    float angle = 0.0f;        //rotation angle in degrees
    bool interacting = false; //prevents horror motion from overriding E
};

class FlickeringHeartMonitor : public Interactable {
public:
    FlickeringHeartMonitor(Model* monitorModel);
    void animate(float t) override;
    void reset() override;
    void horrorIdle(float time) override;
    void draw(Shader& shader) override;

private:
    Model* model;
    float glow = 0.0f;         //colour intensity
    bool interacting = false; //prevents horror motion from overriding E
};

class PulsingOxygenTank : public Interactable {
public:
    PulsingOxygenTank(Model* tankModel);
    void animate(float t) override;
    void reset() override;
    void horrorIdle(float time) override;
    void draw(Shader& shader) override;

private:
    Model* model;
    float scale = 1.0f;        //current size
    bool interacting = false; //prevents horror motion from overriding E
};

class Scene2 : public Scene {
public:
    ~Scene2() override;
    //Load once, then update and draw every frame while the scene is active.
    void load() override;
    void update(float dt, float time, bool horror) override;
    void draw(Shader& shader) override;
    Bounds bounds() override;
    LightSetup lights() override;
    glm::vec3 spawnPoint() override;
    glm::vec3 sceneCenter() override;
    float sceneSize() override;

private:
    //Previous frame state, used to detect when horror mode is switched off.
    bool wasHorror = false;
    //Smart pointers own the models and release them automatically.
    std::unique_ptr<Ground> floor;
    std::unique_ptr<Model> operatingTable;
    std::unique_ptr<Model> medicalCabinet;
    std::unique_ptr<Model> ivStand;
    std::unique_ptr<Model> instrumentTrolley;
    std::unique_ptr<Model> wheelchair;
    std::unique_ptr<Model> surgicalLamp;
    std::unique_ptr<Model> heartMonitor;
    std::unique_ptr<Model> oxygenTank;
    std::unique_ptr<Model> walls;
};