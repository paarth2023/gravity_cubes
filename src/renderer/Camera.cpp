#include "Camera.h"


Camera::Camera(float fovy, float aspect, float near, float far, glm::vec3 cameraPos, glm::vec3 cameraFront, glm::vec3 cameraUp, float lastX, float lastY) : fovy(fovy), aspect(aspect), near(near), far(far), cameraPos(cameraPos), cameraFront(cameraFront), cameraUp(cameraUp), lastX(lastX), lastY(lastY)
{
}

glm::mat4 Camera::getViewMatrix()
{
	return glm::lookAt(cameraPos, cameraFront + cameraPos, cameraUp);
}


glm::mat4 Camera::getProjectionMatrix()
{
	return glm::perspective(fovy, aspect, near, far);
}

void Camera::keyboardInput(Direction dir, float dt)
{
	const float speed = 2.0f * dt;
	if (dir == Direction::up) {
		cameraPos += speed * cameraFront;
	}
	if (dir == Direction::down) {
		cameraPos -= speed * cameraFront;
	}
	if (dir == Direction::right) {
		cameraPos += glm::normalize(glm::cross(cameraFront, cameraUp)) * speed;
	}
	if (dir == Direction::left) {
		cameraPos -= glm::normalize(glm::cross(cameraFront, cameraUp)) * speed;
	}
}


void Camera::mouseInput(float xpos, float ypos)
{
	if (firstMouse) {
		lastX = xpos;
		lastY = ypos;
		firstMouse = false;
	}
	float xoffset = xpos - lastX;
	float yoffset = lastY - ypos;
	lastX = xpos;
	lastY = ypos;

	float sensitivity = 0.05f;
	xoffset *= sensitivity;
	yoffset *= sensitivity;

	yaw += xoffset;
	pitch += yoffset;

	if (pitch > 89.0f) {
		pitch = 89.0f;
	}
	if (pitch < -89.0f) {
		pitch = -89.0f;
	}

	glm::vec3 direction;
	direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
	direction.y = sin(glm::radians(pitch));
	direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
	cameraFront = glm::normalize(direction);
}