#include "ScenePhase1.h"
#include "ResourceManager/ResourceManager.h"
#include "Mesh/MeshGenerator/MeshIndicesGenerator.h"

ScenePhase1::ScenePhase1(ApplicationBase* app) : Scene(app)
{
	ResourceManager& rm = ResourceManager::GetInstance();
	std::vector<ShaderInput> shaderInputs = {
		{"assets/Shaders/phase1/default.vert", GL_VERTEX_SHADER},
		{"assets/Shaders/phase1/default.frag", GL_FRAGMENT_SHADER}
	};
	shaderPtr = rm.GetOrLoadShader("ShaderPhase1", shaderInputs);
	TextureSettings ts = { false, false, GL_NEAREST, GL_NEAREST, GL_CLAMP_TO_EDGE };
	terrainStructureTexturePtr = rm.GetOrLoadTexture("TerrainStructure1025x1025", "assets/Textures/ps_height_1k.png", 0, ts);
	TextureSettings colorTs = { true, true, GL_LINEAR_MIPMAP_LINEAR, GL_LINEAR, GL_CLAMP_TO_EDGE };
	terrainColorTexturePtr = rm.GetOrLoadTexture("TerrainColor4096x4096", "assets/Textures/ps_texture_4k.png", 1, colorTs);

	VAOPtr = std::make_unique<VAO<GLfloat>>();
	VAOPtr->Bind();

	camera.SetOrientation(glm::vec3(0.0f, -0.25f, -1.0f));
	camera.SetSpeed(5000.0f);
}

ScenePhase1::~ScenePhase1() {}

void ScenePhase1::Start()
{
	std::vector<GLuint> indices = MeshIndicesGenerator::GenerateQuadraticMesh(1024, 1024, GL_TRIANGLE_STRIP);
	EBOPtr = std::make_unique<EBO<GLuint>>(indices);
	VAOPtr->Unbind();
	EBOPtr->Unbind();

	terrainStructureTexturePtr->Bind();
	int textureUnit = terrainStructureTexturePtr->GetTextureUnit();
	shaderPtr->Activate();
	shaderPtr->setTextureUnit("uHeightMap", textureUnit);

	terrainColorTexturePtr->Bind();
	textureUnit = terrainColorTexturePtr->GetTextureUnit();
	shaderPtr->setTextureUnit("uColorMap", textureUnit);

	glEnable(GL_PRIMITIVE_RESTART);
	glPrimitiveRestartIndex(0xffffffff);
	glEnable(GL_DEPTH_TEST);
}

void ScenePhase1::Update(float deltaTime)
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

	glm::mat4 projView = camera.GetProjViewMatrix(fov, 50.0f, 500000.0f, data.width, data.height);
	shaderPtr->Activate();
	shaderPtr->setMatrix("uProjView", projView);
	shaderPtr->setFloat("uHeightScale", heightScale);
	shaderPtr->setFloat("uWidthScale", widthScale);
}

void ScenePhase1::Render()
{
	glClearColor(0.651f, 0.812f, 0.949f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	VAOPtr->Bind();
	int indicesNum = ((1025 << 1) + 1) * 1024;
	glDrawElements(GL_TRIANGLE_STRIP, indicesNum, GL_UNSIGNED_INT, 0);
}

void ScenePhase1::OnImGuiRender()
{
	ImGui::SliderFloat("Height scale", &heightScale, 0.001f, 1.0f);
	ImGui::SliderFloat("Width scale", &widthScale, 0.001f, 1.0f);
}

void ScenePhase1::OnScroll(double xoffset, double yoffset)
{
	fov -= (float)yoffset;
	if (fov < 1.0f)
		fov = 1.0f;
	if (fov > 45.0f)
		fov = 45.0f;
}