#pragma once

#include <glm/glm.hpp>

class Cube;

struct Body {
	bool isStatic = false;
	glm::dvec3 position{ 0.0 };
	glm::dvec3 velocity{ 0.0 };
	glm::dvec3 acceleration{ 0.0 };
	double mass = 1.0;
	const Cube* mesh = nullptr;
};