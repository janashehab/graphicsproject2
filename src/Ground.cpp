#include "Ground.h"

//Scene 1 and Scene 2 pass the downloaded model's path to the constructor
//The constructor loads the model
//draw btakhod el shader w el transformation matrix
//pass to draw el f model file
Ground::Ground(const std::string& path)
    : floorModel(path)
{
}

void Ground::draw(Shader& shader, const glm::mat4& model)
{

    shader.setMat4("model", model);
    floorModel.draw(shader);
}
