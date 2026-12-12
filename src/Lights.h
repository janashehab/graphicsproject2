#pragma once

#include "Shader.h"

#include <glm/glm.hpp>

extern const char* lightingVS;
extern const char* lightingFS;


struct LightSetup {

    //directional light param
    glm::vec3 dirDir;
    glm::vec3 dirColor;
    //point light param
    glm::vec3 pointPos;
    glm::vec3 pointColor;
    //spot light param
    glm::vec3 spotPos;
    glm::vec3 spotDir;
    glm::vec3 spotColor;
    float spotCutoff;
    float spotOuter;
};

struct LightControls {
    float intensity = 1.0f;
    bool directionalEnabled = true;
    bool pointEnabled = true;
    bool spotEnabled = true;
    bool fogEnabled = true;
};

void applyLights(Shader& shader, const LightSetup& lights, float time, bool horror,
                 const LightControls& controls = LightControls{});
