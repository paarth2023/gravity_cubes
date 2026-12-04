#pragma once

#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/glm.hpp>
#include "Shader.h"

struct Vertex {
	glm::vec3 position;
	glm::vec3 normal;
};

class Cube {
public:
	GLuint VAO;
	float scaling_factor;
	Shader shader;
	Cube(Shader& shader, float scaling_factor);
	void initRenderData();
	void Draw(glm::vec3 position) const;
};