#include "ScenePhase0.h"
#include "ResourceManager/ResourceManager.h"

ScenePhase0::ScenePhase0(ApplicationBase* app) : Scene(app) 
{
	ResourceManager& rm = ResourceManager::GetInstance();
	shaderPtr = rm.GetOrLoadShader("BasicShader", "assets/Shaders/phase0/default.vert", "assets/Shaders/phase0/default.frag");
	VAOPtr = std::make_unique<VAO<GLfloat>>();
	VAOPtr->Bind();

	VBOPtr = std::make_unique<VBO<GLfloat>>(sizeof(vertexData), vertexData);
	EBOPtr = std::make_unique<EBO<GLuint>>(sizeof(indices), indices);

	VAOPtr->LinkAttrib(*VBOPtr, 0, 3, GL_FLOAT, 6 * sizeof(GLfloat), (void*)0);
	VAOPtr->LinkAttrib(*VBOPtr, 1, 3, GL_FLOAT, 6 * sizeof(GLfloat), (void*)(3 * sizeof(GLfloat)));

	VAOPtr->Unbind();
	VBOPtr->Unbind();
	EBOPtr->Unbind();
}

ScenePhase0::~ScenePhase0() 
{
	glEnable(GL_DEPTH_TEST);
}

void ScenePhase0::Update(float deltaTime)
{
	GLFWwindow* win = app->GetGLFWWindow();
	WindowData& data = Window::GetUserData(win);
	if (data.width == 0 || data.height == 0) 
		return;

	ImGuiIO& io = ImGui::GetIO();
	if (!io.WantCaptureMouse)
	{
		camera.Inputs(win, deltaTime, data.width, data.height);
	}

	glm::mat4 projView = camera.GetProjViewMatrix(fov, 0.1f, 100.0f, data.width, data.height);
	shaderPtr->Activate();
	shaderPtr->setMatrix("uProjView", projView);
	shaderPtr->setFloat("uScaleFactor", scaleFactor);
}

void ScenePhase0::Render()
{
	glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	VAOPtr->Bind();

	glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}

void ScenePhase0::OnImGuiRender()
{
	ImGui::SliderFloat("Scale", &scaleFactor, 0.1f, 10.0f);
}

void ScenePhase0::OnScroll(double xoffset, double yoffset)
{
	fov -= (float)yoffset;
	if (fov < 1.0f)
		fov = 1.0f;
	if (fov > 45.0f)
		fov = 45.0f;
}