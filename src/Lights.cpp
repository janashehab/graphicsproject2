#include "Lights.h"
#include <cmath>   // sin (horror flicker)
#include <glm/gtc/matrix_transform.hpp>

const char* lightingVS = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoords;

out vec3 FragPos;
out vec3 Normal;
out vec2 TexCoords;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    FragPos = vec3(model * vec4(aPos, 1.0));
    Normal = mat3(transpose(inverse(model))) * aNormal;
    TexCoords = aTexCoords;

    gl_Position = projection * view * vec4(FragPos, 1.0);
}
)";

const char* lightingFS = R"(
#version 330 core
out vec4 FragColor;

struct Material {
    sampler2D texture_diffuse1;
    sampler2D texture_specular1;
    float shininess;
};

struct DirLight {
    vec3 direction;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct PointLight {
    vec3 position;

    float constant;
    float linear;
    float quadratic;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

struct SpotLight {
    vec3 position;
    vec3 direction;
    float cutOff;
    float outerCutOff;

    float constant;
    float linear;
    float quadratic;

    vec3 ambient;
    vec3 diffuse;
    vec3 specular;
};

#define NR_POINT_LIGHTS 1

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoords;

uniform vec3 viewPos;
uniform vec3 uTint;
uniform bool uHorror;
uniform bool uFogEnabled;
uniform DirLight dirLight;
uniform PointLight pointLights[NR_POINT_LIGHTS];
uniform SpotLight spotLight;
uniform Material material;

// function prototypes
vec3 CalcDirLight(DirLight light, vec3 normal, vec3 viewDir);
vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir);
vec3 CalcSpotLight(SpotLight light, vec3 normal, vec3 fragPos, vec3 viewDir);

void main()
{
    // properties
    vec3 norm = normalize(Normal);
    vec3 viewDir = normalize(viewPos - FragPos);

    // phase 1: directional lighting
    vec3 result = CalcDirLight(dirLight, norm, viewDir);
    // phase 2: point lights
    for (int i = 0; i < NR_POINT_LIGHTS; i++)
        result += CalcPointLight(pointLights[i], norm, FragPos, viewDir);
    // phase 3: spot light
    result += CalcSpotLight(spotLight, norm, FragPos, viewDir);

    FragColor = vec4(result * uTint, 1.0);
    if (uHorror && uFogEnabled) {
        // Project distance fog, applied after the lighting and object tint.
        float distance = length(viewPos - FragPos);
        float fogAmount = clamp((distance - 4.5) / 13.5, 0.0, 1.0);
        FragColor.rgb = mix(FragColor.rgb, vec3(0.02, 0.02, 0.03), fogAmount);
    }
}

// calculates the color when using a directional light.
vec3 CalcDirLight(DirLight light, vec3 normal, vec3 viewDir)
{
    vec3 lightDir = normalize(-light.direction);
    // diffuse shading
    float diff = max(dot(normal, lightDir), 0.0);
    // specular shading
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    // combine results
    vec3 ambient = light.ambient * vec3(texture(material.texture_diffuse1, TexCoords));
    vec3 diffuse = light.diffuse * diff * vec3(texture(material.texture_diffuse1, TexCoords));
    vec3 specular = light.specular * spec * vec3(texture(material.texture_specular1, TexCoords));
    return (ambient + diffuse + specular);
}

// calculates the color when using a point light.
vec3 CalcPointLight(PointLight light, vec3 normal, vec3 fragPos, vec3 viewDir)
{
    vec3 lightDir = normalize(light.position - fragPos);
    // diffuse shading
    float diff = max(dot(normal, lightDir), 0.0);
    // specular shading
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    // attenuation
    float distance = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));
    // combine results
    vec3 ambient = light.ambient * vec3(texture(material.texture_diffuse1, TexCoords));
    vec3 diffuse = light.diffuse * diff * vec3(texture(material.texture_diffuse1, TexCoords));
    vec3 specular = light.specular * spec * vec3(texture(material.texture_specular1, TexCoords));
    ambient *= attenuation;
    diffuse *= attenuation;
    specular *= attenuation;
    return (ambient + diffuse + specular);
}

// calculates the color when using a spot light.
vec3 CalcSpotLight(SpotLight light, vec3 normal, vec3 fragPos, vec3 viewDir)
{
    vec3 lightDir = normalize(light.position - fragPos);
    // diffuse shading
    float diff = max(dot(normal, lightDir), 0.0);
    // specular shading
    vec3 reflectDir = reflect(-lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), material.shininess);
    // attenuation
    float distance = length(light.position - fragPos);
    float attenuation = 1.0 / (light.constant + light.linear * distance + light.quadratic * (distance * distance));
    // spotlight intensity
    float theta = dot(lightDir, normalize(-light.direction));
    float epsilon = light.cutOff - light.outerCutOff;
    float intensity = clamp((theta - light.outerCutOff) / epsilon, 0.0, 1.0);
    // combine results
    vec3 ambient = light.ambient * vec3(texture(material.texture_diffuse1, TexCoords));
    vec3 diffuse = light.diffuse * diff * vec3(texture(material.texture_diffuse1, TexCoords));
    vec3 specular = light.specular * spec * vec3(texture(material.texture_specular1, TexCoords));
    ambient *= attenuation * intensity;
    diffuse *= attenuation * intensity;
    specular *= attenuation * intensity;
    return (ambient + diffuse + specular);
}
)";
// Fog starts at 4.5 units from the camera and reaches full opacity at 18 units.
//ambient is the min intensity the object recieves even when not facing light
//diffuse creates the main shading effect, the brightness of the object depends on how much it is facing the light
//specular creates the shiny effect, the brighter the object is, the shinier it is
//light.specular is the color and strength of the specular highlight
//material.shininess is the ad eh el highlight kebeer fil object(lama bazawwed,el spot bts8ar w sharper)
//texture(material.texture_specular1, TexCoords) is the specular map(which part of the object is shiny)
//texture(material.texture_diffuse1, TexCoords) is the diffuse map(which part of the object is dark)

void applyLights(Shader& shader, const LightSetup& lights, float time, bool horror,
                 const LightControls& controls) {
                    //controls di constant law mahatenahash el default light controls is callled
    // Horror mode: the same lab lighting, but with colours that flicker and turn red.
    // Normal mode passes the scene's colours through unchanged.
    glm::vec3 dirColor   = lights.dirColor;
    glm::vec3 pointColor = lights.pointColor;
    glm::vec3 spotColor  = lights.spotColor;
    glm::vec3 spotDir    = lights.spotDir;
    if (horror) {
        // Flicker = sin waves at different speeds and phases added together
        // shaklo irregular instead of a smooth pulse.
        //brighness multiplier that changes with time
        //baseline brighness = max+lower range  /2
        //amplitude=max-lower range /2
        float flicker = 0.6f + 0.25f * sin(time * 13.0f) + 0.15f * sin(time * 31.0f + 2.094f);
        //slower sin wave
        //sin generates mn -1 -> 1
        //checks at threshold 0.95
        //we check the condition every frame, but it becomes true less frequently because the sine wave is slower.
        if (sin(time * 2.3f) > 0.95f) flicker = 0.05f;   // short blackouts now and then

        glm::vec3 bloodRed(1.0f, 0.70f, 0.55f);
        dirColor   = dirColor * bloodRed * 0.85f;         // darker, red moonlight
        pointColor = pointColor * bloodRed * flicker;    // red, flickering ceiling lamp
        spotColor  = spotColor * flicker;                // flickering flashlight

        //btrooh +-5 degrees
        float swayAngle = 5.0f * sin(time * 1.5f);
        glm::mat4 sway = glm::mat4(1.0f);
        sway = glm::rotate(sway, glm::radians(swayAngle), glm::vec3(0.0f, 0.0f, 1.0f));
        spotDir = glm::mat3(sway) * spotDir;
    }


    dirColor *= controls.directionalEnabled ? controls.intensity : 0.0f;
    pointColor *= controls.pointEnabled ? controls.intensity : 0.0f;
    spotColor *= controls.spotEnabled ? controls.intensity : 0.0f;



    shader.use();
    shader.setBool("uHorror", horror);
    shader.setBool("uFogEnabled", controls.fogEnabled);
    shader.setVec3("uTint", 1.0f, 1.0f, 1.0f);
    shader.setFloat("material.shininess", 32.0f);
// 1/kc+ll+qd^2
//larger den means weaker light
    // directional light
    shader.setVec3("dirLight.direction", lights.dirDir);
    shader.setVec3("dirLight.ambient", dirColor * glm::vec3(0.05f, 0.05f, 0.05f));
    shader.setVec3("dirLight.diffuse", dirColor * glm::vec3(0.4f, 0.4f, 0.4f));
    shader.setVec3("dirLight.specular", dirColor * glm::vec3(0.5f, 0.5f, 0.5f));
    // point light 1
    shader.setVec3("pointLights[0].position", lights.pointPos);
    shader.setVec3("pointLights[0].ambient", pointColor * glm::vec3(0.05f, 0.05f, 0.05f));
    shader.setVec3("pointLights[0].diffuse", pointColor * glm::vec3(0.8f, 0.8f, 0.8f));
    shader.setVec3("pointLights[0].specular", pointColor * glm::vec3(1.0f, 1.0f, 1.0f));
    //how light weakens with distance
    shader.setFloat("pointLights[0].constant", 1.0f);
    shader.setFloat("pointLights[0].linear", 0.09f);
    shader.setFloat("pointLights[0].quadratic", 0.032f);
    // spotLight
    shader.setVec3("spotLight.position", lights.spotPos);
    shader.setVec3("spotLight.direction", spotDir);
    //no background color
    shader.setVec3("spotLight.ambient", spotColor * glm::vec3(0.0f, 0.0f, 0.0f));
    shader.setVec3("spotLight.diffuse", spotColor * glm::vec3(1.0f, 1.0f, 1.0f));
    shader.setVec3("spotLight.specular", spotColor * glm::vec3(1.0f, 1.0f, 1.0f));
    shader.setFloat("spotLight.constant", 1.0f);
    shader.setFloat("spotLight.linear", 0.09f);
    shader.setFloat("spotLight.quadratic", 0.032f);
    shader.setFloat("spotLight.cutOff", glm::cos(glm::radians(lights.spotCutoff)));
    shader.setFloat("spotLight.outerCutOff", glm::cos(glm::radians(lights.spotOuter)));
}
