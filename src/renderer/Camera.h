#pragma once

#include <glm/gtc/matrix_transform.hpp>

enum class Direction {
	up, down, right, left
};

class Camera {
public:
	float fovy, aspect, near, far; // projection matrix
	glm::vec3 cameraPos, cameraFront, cameraUp; // view matrix
	float lastX, lastY, yaw = -89.0f, pitch = 0.0f; // mouse movement
	Camera(float fovy, float aspect, float near, float far, glm::vec3 cameraPos, glm::vec3 cameraFront, glm::vec3 cameraUp, float laxtX, float lastY);
	glm::mat4 getViewMatrix();
	glm::mat4 getProjectionMatrix();
	void keyboardInput(Direction dir, float dt);
	void mouseInput(float xpos, float ypos);
private:
	bool firstMouse = true;
};