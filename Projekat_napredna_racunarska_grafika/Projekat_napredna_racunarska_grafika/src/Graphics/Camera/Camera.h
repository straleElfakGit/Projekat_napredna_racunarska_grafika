#ifndef CAMERA_H
#define CAMERA_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

class Camera
{
private:
	glm::vec3 Position;
	glm::vec3 Orientation = glm::vec3(0.0f, 0.0f, -1.0f);
	glm::vec3 Up = glm::vec3(0.0f, 1.0f, 0.0f);

	bool firstClick = true;

	float speed = 20.0f;
	float boostMultiplier = 1.0f;
	float sensitivity = 100.0f;

	void PerformMovement(GLFWwindow* window, float deltaTime);
	void PerformRotation(GLFWwindow* window, float deltaTime);
	void MouseInput(GLFWwindow* window, int width, int height);
public:
	Camera(const glm::vec3& position);

	glm::mat4 GetViewMatrix() const;
	glm::mat4 GetProjectionMatrix(float FOVdeg, float nearPlane, float farPlane, int width, int height) const;
	glm::mat4 GetProjViewMatrix(float FOVdeg, float nearPlane, float farPlane, int width, int height) const;

	void Inputs(GLFWwindow* window, float deltaTime, int width, int height);

	void SetSpeed(float newSpeed) { speed = newSpeed; }
	float GetSpeed() const { return speed; }

	void SetPosition(const glm::vec3& pos) { Position = pos; }
	glm::vec3 GetPosition() const { return Position; }

	void SetOrientation(const glm::vec3& dir) { Orientation = glm::normalize(dir); }
	glm::vec3 GetOrientation() const { return Orientation; }
};

#endif // !CAMERA_H

