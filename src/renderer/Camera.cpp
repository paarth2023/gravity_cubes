#include "Camera.h"


Camera::Camera(float fovy, float aspect, float near, float far, glm::vec3 cameraPos, glm::vec3 cameraFront, glm::vec3 cameraUp) : fovy(fovy), aspect(aspect), near(near), far(far), cameraPos(cameraPos), cameraFront(cameraFront), cameraUp(cameraUp)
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