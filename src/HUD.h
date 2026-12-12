#pragma once


class HUD {
public:
    void init();                    
    void draw(int activeButton);    

private:
    unsigned int shaderProgram = 0;
    unsigned int VAO = 0;
    unsigned int VBO = 0;
    int locTransform = -1;
    int locHighlight = -1;
};


int hudButtonAt(float ndcX, float ndcY);
