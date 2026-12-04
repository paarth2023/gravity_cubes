#include <iostream>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include "renderer/Shader.h"
#include "renderer/Cube.h"
#include "renderer/Camera.h"

unsigned int screenWidth = 800;
unsigned int screenHeight = 600;

void mouseCallback(GLFWwindow* window, double xpos, double ypos)
{
	Camera* camera = static_cast<Camera*>(glfwGetWindowUserPointer(window));
	camera->mouseInput((float)xpos, (float)ypos);
}

void keyboardInput(GLFWwindow* window, float dt)
{
	Camera* camera = static_cast<Camera*>(glfwGetWindowUserPointer(window));
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
		camera->keyboardInput(Direction::up, dt);
	}
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
		camera->keyboardInput(Direction::down, dt);
	}
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
		camera->keyboardInput(Direction::left, dt);
	}
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
		camera->keyboardInput(Direction::right, dt);
	}

	if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, true);
	}
}

int main(void)
{
	std::cout << "Hello, World" << std::endl;
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
	GLFWwindow* window = glfwCreateWindow(screenWidth, screenHeight, "GRAVITY", nullptr, nullptr);
	if (!window) {
		std::cout << "Failed to create a window" << std::endl;
		glfwTerminate();
		return 1;
	}
	glfwMakeContextCurrent(window);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glfwSetCursorPosCallback(window, mouseCallback);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cout << "Failed to init glad" << std::endl;
		return 1;
	}

	glViewport(0, 0, screenWidth, screenHeight);

	Camera camera(glm::radians(45.0f), (float)screenWidth / (float)screenHeight, 0.1f, 100.0f, glm::vec3(0.0f, 0.0f, 3.0f), glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(0.0f, 1.0f, 0.0f), (float)screenWidth / 2.0f, (float)screenHeight / 2.0f);
	glfwSetWindowUserPointer(window, &camera);

	// Init light source shader
	Shader lightSourceShader("assets/shaders/lightsource.vert", "assets/shaders/lightsource.frag");
	Cube lightSource(lightSourceShader, 0.775f);
	glm::vec3 lightSourcePosition(0.0f);

	// Init lit cube shader
	Shader litCubeShader("assets/shaders/litcubeshader.vert", "assets/shaders/litcubeshader.frag");
	Cube litCube(litCubeShader, 0.2f);
	glm::vec3 litCubePosition(0.2f, 0.7f, 0.8f);
	glm::vec3 lightColor(1.0f);
	glm::vec3 objectColor(0.8f, 0.5f, 0.2f);
	litCubeShader.Use();
	glUniform3fv(glGetUniformLocation(litCubeShader.ID, "lightColor"), 1, &lightColor[0]);
	glUniform3fv(glGetUniformLocation(litCubeShader.ID, "objectColor"), 1, &objectColor[0]);
	glUniform3fv(glGetUniformLocation(litCubeShader.ID, "lightPos"), 1, &lightSourcePosition[0]);

	// Initialize values for delta time
	float prevTime = 0.0f;
	float deltaTime = 0.0f;

	// opengl related settings
	glEnable(GL_DEPTH_TEST);
	glClearColor(0.1f, 0.1f, 0.1f, 1.0f);

	while (!glfwWindowShouldClose(window)) {
		glfwPollEvents();
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		// Delta time 
		double currTime = glfwGetTime();
		float frameTime = static_cast<float>(currTime);
		deltaTime = frameTime - prevTime;
		prevTime = frameTime;

		// handle keyboard input
		keyboardInput(window, deltaTime);

		// light source cube related stuff
		lightSourceShader.Use();
		glUniformMatrix4fv(glGetUniformLocation(lightSourceShader.ID, "projection"), 1, GL_FALSE, &camera.getProjectionMatrix()[0][0]);
		glUniformMatrix4fv(glGetUniformLocation(lightSourceShader.ID, "view"), 1, GL_FALSE, &camera.getViewMatrix()[0][0]);
		lightSource.Draw(lightSourcePosition);

		litCubeShader.Use();
		glUniformMatrix4fv(glGetUniformLocation(litCubeShader.ID, "projection"), 1, GL_FALSE, &camera.getProjectionMatrix()[0][0]);
		glUniformMatrix4fv(glGetUniformLocation(litCubeShader.ID, "view"), 1, GL_FALSE, &camera.getViewMatrix()[0][0]);
		litCube.Draw(litCubePosition);

		glfwSwapBuffers(window);
	}
	glfwTerminate();
	return 0;
}