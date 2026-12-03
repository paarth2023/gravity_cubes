#include "Shader.h"
#include <fstream>
#include <sstream>
#include <string>


std::string Shader::readFile(const std::filesystem::path& path)
{
	std::ifstream file(path);
	if (!file.is_open()) {
		throw std::runtime_error("Failed to open shader file");
	}

	std::stringstream buffer;
	buffer << file.rdbuf();
	return buffer.str();
}


Shader::Shader(const std::filesystem::path& vertexPath, const std::filesystem::path& fragmentPath)
{
	GLuint vertexID, fragmentID;
	std::string vertexShaderSource = readFile(vertexPath);
	std::string fragmentShaderSource = readFile(fragmentPath);
	vertexID = glCreateShader(GL_VERTEX_SHADER);
	const char* vertexShaderCode = vertexShaderSource.c_str();
	glShaderSource(vertexID, 1, &vertexShaderCode, nullptr);
	glCompileShader(vertexID);
	fragmentID = glCreateShader(GL_FRAGMENT_SHADER);
	const char* fragmentShaderCode = fragmentShaderSource.c_str();
	glShaderSource(fragmentID, 1, &fragmentShaderCode, nullptr);
	glCompileShader(fragmentID);
	ID = glCreateProgram();
	glAttachShader(ID, vertexID);
	glAttachShader(ID, fragmentID);
	glLinkProgram(ID);
	glDeleteShader(vertexID);
	glDeleteShader(fragmentID);
}


void Shader::Use()
{
	glUseProgram(ID);
}