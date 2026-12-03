#pragma once
#include <string>

unsigned int LoadTexture(const std::string& path, const std::string &directory = "", bool flip = true);
unsigned int LoadCubemap(std::vector<std::string> skybox_faces);