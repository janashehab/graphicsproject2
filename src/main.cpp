#define GLAD_GL_IMPLEMENTATION
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include "Camera.h"
#include <vector>                       // TEMP (grid)
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// TODO (Member A): create the OpenGL window, the main loop, and delta time.
// Consult the supplied DMET 502 materials on window creation and frame timing.
// Create an OpenGL 3.3 core context. The labs request 4.3, which macOS cannot provide.
// GLSL written for this project uses #version 330 core.

int g_screenWidth = 1280;
int g_screenHeight = 720;

void framebufferSizeCallback(GLFWwindow* window, int width, int height) {
 g_screenWidth = width;
    g_screenHeight = height;
    glViewport(0, 0, width, height);
}


//TEMPPPPPP: test room (delete when B's Shader/Model and C/D's scenes are done) 
const char* vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;
out vec3 vColor;
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    vColor = aColor;
}
)";

const char* fragmentShaderSource = R"(
#version 330 core
in vec3 vColor;
out vec4 FragColor;
void main()
{
    FragColor = vec4(vColor, 1.0);
}
)";
const float CUBE_VERTICES[] = {
    // positions             // colours
    // Front face (+Z) - red
    -0.5f, -0.5f,  0.5f,     0.9f, 0.2f, 0.2f,
     0.5f, -0.5f,  0.5f,     0.9f, 0.2f, 0.2f,
     0.5f,  0.5f,  0.5f,     0.9f, 0.2f, 0.2f,
     0.5f,  0.5f,  0.5f,     0.9f, 0.2f, 0.2f,
    -0.5f,  0.5f,  0.5f,     0.9f, 0.2f, 0.2f,
    -0.5f, -0.5f,  0.5f,     0.9f, 0.2f, 0.2f,

    // Back face (-Z) - green
     0.5f, -0.5f, -0.5f,     0.2f, 0.8f, 0.3f,
    -0.5f, -0.5f, -0.5f,     0.2f, 0.8f, 0.3f,
    -0.5f,  0.5f, -0.5f,     0.2f, 0.8f, 0.3f,
    -0.5f,  0.5f, -0.5f,     0.2f, 0.8f, 0.3f,
     0.5f,  0.5f, -0.5f,     0.2f, 0.8f, 0.3f,
     0.5f, -0.5f, -0.5f,     0.2f, 0.8f, 0.3f,

     // Left face (-X) - blue
     -0.5f, -0.5f, -0.5f,     0.2f, 0.4f, 0.9f,
     -0.5f, -0.5f,  0.5f,     0.2f, 0.4f, 0.9f,
     -0.5f,  0.5f,  0.5f,     0.2f, 0.4f, 0.9f,
     -0.5f,  0.5f,  0.5f,     0.2f, 0.4f, 0.9f,
     -0.5f,  0.5f, -0.5f,     0.2f, 0.4f, 0.9f,
     -0.5f, -0.5f, -0.5f,     0.2f, 0.4f, 0.9f,

     // Right face (+X) - yellow
      0.5f, -0.5f,  0.5f,     0.95f, 0.85f, 0.2f,
      0.5f, -0.5f, -0.5f,     0.95f, 0.85f, 0.2f,
      0.5f,  0.5f, -0.5f,     0.95f, 0.85f, 0.2f,
      0.5f,  0.5f, -0.5f,     0.95f, 0.85f, 0.2f,
      0.5f,  0.5f,  0.5f,     0.95f, 0.85f, 0.2f,
      0.5f, -0.5f,  0.5f,     0.95f, 0.85f, 0.2f,

      // Top face (+Y) - cyan
      -0.5f,  0.5f,  0.5f,     0.2f, 0.85f, 0.9f,
       0.5f,  0.5f,  0.5f,     0.2f, 0.85f, 0.9f,
       0.5f,  0.5f, -0.5f,     0.2f, 0.85f, 0.9f,
       0.5f,  0.5f, -0.5f,     0.2f, 0.85f, 0.9f,
      -0.5f,  0.5f, -0.5f,     0.2f, 0.85f, 0.9f,
      -0.5f,  0.5f,  0.5f,     0.2f, 0.85f, 0.9f,

      // Bottom face (-Y) - magenta
      -0.5f, -0.5f, -0.5f,     0.85f, 0.3f, 0.85f,
       0.5f, -0.5f, -0.5f,     0.85f, 0.3f, 0.85f,
       0.5f, -0.5f,  0.5f,     0.85f, 0.3f, 0.85f,
       0.5f, -0.5f,  0.5f,     0.85f, 0.3f, 0.85f,
      -0.5f, -0.5f,  0.5f,     0.85f, 0.3f, 0.85f,
      -0.5f, -0.5f, -0.5f,     0.85f, 0.3f, 0.85f,
};
    std::vector<float> createGridVertices(int halfSize)
{
    std::vector<float> v;

    auto pushVertex = [&v](float x, float y, float z, float c) {
        v.push_back(x); v.push_back(y); v.push_back(z);   // position
        v.push_back(c); v.push_back(c); v.push_back(c);   // grey colour (r = g = b)
        };

    for (int i = -halfSize; i <= halfSize; ++i) {
        float colour = (i % 10 == 0) ? 0.55f : 0.30f;   // brighter every 10 units
        float p = static_cast<float>(i);
        float h = static_cast<float>(halfSize);

        // Line parallel to the Z axis (runs "into the screen"), at x = p
        pushVertex(p, 0.0f, -h, colour);
        pushVertex(p, 0.0f, h, colour);

        // Line parallel to the X axis (runs left-right), at z = p
        pushVertex(-h, 0.0f, p, colour);
        pushVertex(h, 0.0f, p, colour);
    }
    return v;
}

struct Mesh
{
    GLuint  vao = 0;              // remembers HOW to read the vertex buffer
    GLuint  vbo = 0;              // the raw vertex bytes stored on the GPU
    GLsizei vertexCount = 0;              // how many vertices glDrawArrays should draw
    GLenum  drawMode = GL_TRIANGLES;   // GL_TRIANGLES for solids, GL_LINES for grid/axes
};

Mesh createMesh(const float* data, size_t sizeInBytes, GLenum drawMode)
{
    Mesh mesh;
    mesh.drawMode = drawMode;
    mesh.vertexCount = static_cast<GLsizei>(sizeInBytes / (6 * sizeof(float)));  // 6 floats per vertex

    glGenVertexArrays(1, &mesh.vao);
    glGenBuffers(1, &mesh.vbo);

    glBindVertexArray(mesh.vao);
    glBindBuffer(GL_ARRAY_BUFFER, mesh.vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeInBytes, data, GL_STATIC_DRAW);

    // Attribute 0 = position: 3 floats, starting at byte 0, stride of 6 floats.
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Attribute 1 = colour: 3 floats, starting 3 floats into each vertex, same stride.
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    return mesh;
}

void drawMesh(const Mesh& mesh, GLint locModel, const glm::mat4& model)
{
    glUniformMatrix4fv(locModel, 1, GL_FALSE, glm::value_ptr(model));
    glBindVertexArray(mesh.vao);
    glDrawArrays(mesh.drawMode, 0, mesh.vertexCount);
}


GLuint compileShader(GLenum type, const char* source)
{
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    int success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        std::cerr << "Shader compile error ("
            << (type == GL_VERTEX_SHADER ? "vertex" : "fragment")
            << "):\n" << infoLog << std::endl;
    }
    return shader;
}

///TEMP ends hena

////
Camera camera(glm::vec3(0.0f, 1.6f, 8.0f));   // eye height 1.6 m, 8 m back, facing -Z (yaw -90)

int main() {
    if (!glfwInit()) {
        std::cerr << "Failed to init GLFW\n";
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); //
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);//
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

GLFWwindow* window = glfwCreateWindow(g_screenWidth, g_screenHeight, "Abandoned Hospital", nullptr, nullptr);//
    if (!window) {
        std::cerr << "Failed to create window\n";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
glfwSwapInterval(1); //added
glfwSetFramebufferSizeCallback(window, framebufferSizeCallback); //added

    int version = gladLoadGL(glfwGetProcAddress);
    if (version == 0) {
        printf("Failed to initialize OpenGL context\n");
        return -1;
    }
        glViewport(0, 0, g_screenWidth, g_screenHeight);
    glEnable(GL_DEPTH_TEST);

    float lastFrame = (float)glfwGetTime();


    //TEMPPPPPPPPPPP: build the test shader and meshes 
    GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexShaderSource);
    GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);
    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    GLint locModel      = glGetUniformLocation(shaderProgram, "model");
    GLint locView       = glGetUniformLocation(shaderProgram, "view");
    GLint locProjection = glGetUniformLocation(shaderProgram, "projection");

    Mesh cubeMesh = createMesh(CUBE_VERTICES, sizeof(CUBE_VERTICES), GL_TRIANGLES);
    std::vector<float> gridVertices = createGridVertices(5);
    Mesh gridMesh = createMesh(gridVertices.data(), gridVertices.size() * sizeof(float), GL_LINES);
    // END TEMPPPPPPPPPPPPPPPPP

    while (!glfwWindowShouldClose(window)) {
        float currentFrame = (float)glfwGetTime();
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        glClearColor(0.02f, 0.02f, 0.03f, 1.0f);              // almost black(horror hospital
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        //baaden nhot el input, update, draw
        //TEMPPPPPPPPPPP: draw the test room

              //TEMPPPPPPPPPPPP for step 3
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) camera.ProcessKeyboard(FORWARD, deltaTime);
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) camera.ProcessKeyboard(BACKWARD, deltaTime);
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) camera.ProcessKeyboard(LEFT, deltaTime);
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) camera.ProcessKeyboard(RIGHT, deltaTime);


        glUseProgram(shaderProgram);

                glm::mat4 view = camera.GetViewMatrix();

        float aspect = (g_screenHeight > 0) ? (float)g_screenWidth / (float)g_screenHeight : 1.0f;
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), aspect, 0.1f, 100.0f);
        glUniformMatrix4fv(locView, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(locProjection, 1, GL_FALSE, glm::value_ptr(projection));

        drawMesh(gridMesh, locModel, glm::mat4(1.0f));                // floor: 10 x 10 m

        for (float x : { -5.0f, 5.0f }) {                             // 4 corner pillars
            for (float z : { -5.0f, 5.0f }) {
                glm::mat4 model = glm::mat4(1.0f);
                model = glm::translate(model, glm::vec3(x, 1.5f, z));
                model = glm::scale(model, glm::vec3(0.3f, 3.0f, 0.3f));
                drawMesh(cubeMesh, locModel, model);
            }
        }

        glm::mat4 middle = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.5f, 0.0f));
        drawMesh(cubeMesh, locModel, middle);                         // fake interactive object (Step 10)
        //END TEMPPPPPPPPPPPPPPP




        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
