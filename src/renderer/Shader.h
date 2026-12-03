#pragma once

#include <glad/glad.h>
#include <filesystem>

class Shader {
public:
	GLuint ID;
	Shader(const std::filesystem::path& vertexPath, const std::filesystem::path& fragmentPath);
	void Use();
private:
	std::string readFile(const std::filesystem::path& path);
};