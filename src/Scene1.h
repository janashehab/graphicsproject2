#pragma once

#include "Scene.h"
#include "Model.h"

#include <memory>

class Scene1 : public Scene {
public:
    void load() override;
    void update(float dt, float time, bool horror) override;
    void draw(Shader& shader) override;
    Bounds bounds() override;
    LightSetup lights() override;
    glm::vec3 spawnPoint() override;
    glm::vec3 sceneCenter() override;
    float sceneSize() override;

private:
    std::unique_ptr<Model> bed;   // empty until load() runs
    std::unique_ptr<Model> chair;
    std::unique_ptr<Model> curtain;
    std::unique_ptr<Model> clock;
    std::unique_ptr<Model> table;
    std::unique_ptr<Model> bin;
    std::unique_ptr<Model> suitcase;
    std::unique_ptr<Model> tv;
    std::unique_ptr<Model> stool;
};