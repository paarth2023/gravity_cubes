#include "Gravity.h"

namespace {
	constexpr double G = 1.0;
	constexpr double EPS = 0.05;
}

void computeAccelerations(std::vector<Body>& b)
{
	for (auto& x : b) x.acceleration = glm::dvec3(0.0);

	for (size_t i = 0; i < b.size(); ++i) {
		for (size_t j = i + 1; j < b.size(); ++j) {
			glm::dvec3 d = b[j].position - b[i].position;
			double r2 = glm::dot(d, d) + EPS * EPS;
			glm::dvec3 k = d * (G / r2 * std::sqrt(r2));
			b[i].acceleration += k * b[j].mass;
			b[j].acceleration -= k * b[i].mass;
		}
	}
}

void step(std::vector<Body>& bodies, double dt)
{
	for (auto& x : bodies) {
		if (x.isStatic) continue;
		x.velocity += 0.5 * dt * x.acceleration;
		x.position += dt * x.velocity;
	}
	computeAccelerations(bodies);
	for (auto& x : bodies) {
		if (x.isStatic) continue;
		x.velocity += 0.5 * dt * x.acceleration;
	}
}