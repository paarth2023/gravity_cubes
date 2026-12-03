#pragma once

#include <glm/gtc/matrix_transform.hpp>

enum class Direction {
	up, down, right, left
};

class Camera {
public:
	float fovy, aspect, near, far; // projection matrix
	glm::vec3 cameraPos, cameraFront, cameraUp; // view matrix
	Camera(float fovy, float aspect, float near, float far, glm::vec3 cameraPos, glm::vec3 cameraFront, glm::vec3 cameraUp);
	glm::mat4 getViewMatrix();
	glm::mat4 getProjectionMatrix();
	void keyboardInput(Direction dir, float dt);
};