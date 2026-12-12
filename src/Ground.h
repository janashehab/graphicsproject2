#pragma once

#include "Model.h"

//ground is itself an imported 3d model with vertecies normals texture coordinates and textures.
class Ground {
public:
    explicit Ground(const std::string& path);
    void draw(Shader& shader, const glm::mat4& model);

private:
    Model floorModel;
};
