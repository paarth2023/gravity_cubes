#pragma once

#include <vector>
#include <cmath>
#include <glm/glm.hpp>
#include "Body.h"

void computeAccelerations(std::vector<Body>& b);
void step(std::vector<Body>& bodies, double dt);