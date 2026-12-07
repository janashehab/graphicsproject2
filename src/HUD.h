#pragma once

// 4 buttons drawn in 2D on top of the 3D scene (Lab 3 style)
class HUD {
public:
    void init();                    // call once, after gladLoadGLLoader
    void draw(int activeButton);    // call last every frame, before swap

private:
    unsigned int shaderProgram = 0;
    unsigned int VAO = 0;
    unsigned int VBO = 0;
    int locTransform = -1;
    int locHighlight = -1;
};

// which button is at this NDC point? 0..3, or -1 for none
int hudButtonAt(float ndcX, float ndcY);
