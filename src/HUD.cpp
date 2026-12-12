#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "HUD.h"
#include <iostream>
#include <cstring>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// Lab 3 shaders, only the version changed to 330
static const char* hudVertexSource = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;
out vec3 vColor;
uniform mat4 u_Transform;
void main()
{
    gl_Position = u_Transform * vec4(aPos, 1.0);
    vColor = aColor;
}
)";

static const char* hudFragmentSource = R"(
#version 330 core
in vec3 vColor;
out vec4 FragColor;
uniform float u_Highlight;
void main()
{
    vec3 finalColor = mix(vColor, vec3(1.0, 1.0, 0.0), u_Highlight);
    FragColor = vec4(finalColor, 1.0);
}
)";

// Button layout in NDC (-1..1): 4 buttons in a row along the top
static const float BUTTON_X[4] = { -0.6f, -0.2f, 0.2f, 0.6f };   // centres
static const float BUTTON_Y = 0.88f;
static const float BUTTON_W = 0.3f;
static const float BUTTON_H = 0.12f;

// Button words, drawn as small squares. Each letter is 3 wide x 5 tall, '#' = a square
static const char* LABELS[4] = { "TOP", "FRONT", "SIDE", "PERSP" };

static const char* letterPixels(char c)
{
    switch (c) {
    case 'D': return "##."  "#.#"  "#.#"  "#.#"  "##.";
    case 'E': return "###"  "#.."  "##."  "#.."  "###";
    case 'F': return "###"  "#.."  "##."  "#.."  "#..";
    case 'I': return "###"  ".#."  ".#."  ".#."  "###";
    case 'N': return "##."  "#.#"  "#.#"  "#.#"  "#.#";
    case 'O': return "###"  "#.#"  "#.#"  "#.#"  "###";
    case 'P': return "###"  "#.#"  "###"  "#.."  "#..";
    case 'R': return "##."  "#.#"  "##."  "#.#"  "#.#";
    case 'S': return "###"  "#.."  "###"  "..#"  "###";
    case 'T': return "###"  ".#."  ".#."  ".#."  ".#.";
    }
    return "...............";
}

// Lab 3 compileShader (static so it doesn't clash with the one in main.cpp)
static GLuint compileHudShader(GLenum type, const char* source)
{
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    int success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        std::cerr << "HUD shader compile error:\n" << infoLog << std::endl;
    }
    return shader;
}

void HUD::init()
{
    GLuint vs = compileHudShader(GL_VERTEX_SHADER, hudVertexSource);
    GLuint fs = compileHudShader(GL_FRAGMENT_SHADER, hudFragmentSource);
    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vs);
    glAttachShader(shaderProgram, fs);
    glLinkProgram(shaderProgram);
    glDeleteShader(vs);
    glDeleteShader(fs);

    locTransform = glGetUniformLocation(shaderProgram, "u_Transform");
    locHighlight = glGetUniformLocation(shaderProgram, "u_Highlight");

    // a unit square (-0.5..0.5) = 2 triangles, dark grey
    float square[] = {
        // position            // colour
        -0.5f, -0.5f, 0.0f,    0.25f, 0.25f, 0.3f,
         0.5f, -0.5f, 0.0f,    0.25f, 0.25f, 0.3f,
         0.5f,  0.5f, 0.0f,    0.35f, 0.35f, 0.4f,

        -0.5f, -0.5f, 0.0f,    0.25f, 0.25f, 0.3f,
         0.5f,  0.5f, 0.0f,    0.35f, 0.35f, 0.4f,
        -0.5f,  0.5f, 0.0f,    0.35f, 0.35f, 0.4f,
    };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(square), square, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);
}

void HUD::draw(int activeButton)
{
    glDisable(GL_DEPTH_TEST);           // 2D on top: never hidden behind the 3D scene

    glUseProgram(shaderProgram);
    glBindVertexArray(VAO);

    for (int i = 0; i < 4; i++) {
        glm::mat4 transform = glm::translate(glm::mat4(1.0f), glm::vec3(BUTTON_X[i], BUTTON_Y, 0.0f));
        transform = glm::scale(transform, glm::vec3(BUTTON_W, BUTTON_H, 1.0f));
        glUniformMatrix4fv(locTransform, 1, GL_FALSE, glm::value_ptr(transform));
        glUniform1f(locHighlight, (i == activeButton) ? 1.0f : 0.0f);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        // the word on the button: yellow on grey, or grey on yellow when the button is active
        glUniform1f(locHighlight, (i == activeButton) ? 0.0f : 1.0f);
        const float PX = 0.011f, PY = 0.014f;              // size of one small square
        int length = (int)std::strlen(LABELS[i]);
        float left = BUTTON_X[i] - (length * 4 - 1) * PX / 2;   // 3 columns + 1 gap per letter, centred
        float top = BUTTON_Y + 5 * PY / 2;
        for (int n = 0; n < length; n++) {
            const char* pixels = letterPixels(LABELS[i][n]);
            for (int p = 0; p < 15; p++) {
                if (pixels[p] != '#') continue;
                float x = left + (n * 4 + p % 3 + 0.5f) * PX;   // p % 3 = column, p / 3 = row
                float y = top - (p / 3 + 0.5f) * PY;
                glm::mat4 t = glm::translate(glm::mat4(1.0f), glm::vec3(x, y, 0.0f));
                t = glm::scale(t, glm::vec3(PX, PY, 1.0f));
                glUniformMatrix4fv(locTransform, 1, GL_FALSE, glm::value_ptr(t));
                glDrawArrays(GL_TRIANGLES, 0, 6);
            }
        }
    }

    glBindVertexArray(0);
    glEnable(GL_DEPTH_TEST);
}

// inside a rectangle = x between left and right AND y between bottom and top
int hudButtonAt(float ndcX, float ndcY)
{
    for (int i = 0; i < 4; i++) {
        bool insideX = ndcX >= BUTTON_X[i] - BUTTON_W / 2 && ndcX <= BUTTON_X[i] + BUTTON_W / 2;
        bool insideY = ndcY >= BUTTON_Y - BUTTON_H / 2 && ndcY <= BUTTON_Y + BUTTON_H / 2;
        if (insideX && insideY) return i;
    }
    return -1;
}
