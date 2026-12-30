#include "ApplicationBase.h"
#include "ResourceManager/ResourceManager.h"
#include "Logging/Logger.h"

ApplicationBase::ApplicationBase()
{
	lastFrameTime = 0.0f;
	
	WindowData windowData;

	windowData.title = "Terrain generation";
	windowData.width = 800;
	windowData.height = 600;
	windowData.VSync = true;
	windowData.app = this;

	window = Window::Create(this, windowData);
}

ApplicationBase::~ApplicationBase()
{
	if (menuScene != nullptr)
		delete menuScene;
	menuScene = nullptr;

	ResourceManager::GetInstance().ClearAll();
}

void ApplicationBase::Run()
{
	ASSERT_MSG(menuScene, "Menu scene nije postavljena");
	Loop();
}

float ApplicationBase::CalculateDeltaTime()
{
	float curTime = static_cast<float>(glfwGetTime());
	float difference = curTime - lastFrameTime;
	lastFrameTime = curTime;
	return difference;
}

void ApplicationBase::OnEventScroll(double xoffset, double yoffset)
{
	Scene* activeScene = menuScene->GetActiveScene();
	if (activeScene) {
		activeScene->OnScroll(xoffset, yoffset);
	}
}

void ApplicationBase::SetMenuScene(SceneMenu* menu)
{
	this->menuScene = menu;
	this->menuScene->ResetActiveScene();
}