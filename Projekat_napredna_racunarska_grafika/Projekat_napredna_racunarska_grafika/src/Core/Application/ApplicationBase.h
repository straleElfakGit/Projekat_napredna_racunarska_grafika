#ifndef APPLICATION_BASE_H
#define APPLICATION_BASE_H

#include "Window/Window.h"
#include "Scene/Scene.h"
#include "Scene/SceneMenu.h"

class ApplicationBase
{
protected:
	float lastFrameTime;
	std::unique_ptr<Window> window;
	SceneMenu* menuScene = nullptr;

	virtual void Loop() = 0;
	virtual void Initialize() = 0;

	float CalculateDeltaTime();

public:
	ApplicationBase();
	virtual ~ApplicationBase();

	void Run();

	void SetMenuScene(SceneMenu* menuScene);

	void OnEventScroll(double xoffset, double yoffset);

	GLFWwindow* GetGLFWWindow() { return window->GetGLFWWindow(); }
};

#endif // !APPLICATION_BASE_H

