#ifndef SCENE_PHASE_1
#define SCENE_PHASE_1

#include <memory>
#include "Scene/Scene.h"
#include "Application/ApplicationBase.h"
#include "Shader.h"
#include "Texture/Texture.h"
#include "Buffers/VAO.h"
#include "Buffers/EBO.h"
#include "Camera/Camera.h"

class ScenePhase1 : public Scene
{
private:
    Shader* shaderPtr = nullptr;
    Texture* terrainStructureTexturePtr = nullptr;
    Texture* terrainColorTexturePtr = nullptr;

    std::unique_ptr<VAO<GLfloat>> VAOPtr;
    std::unique_ptr<EBO<GLuint>> EBOPtr;

    Camera camera{ glm::vec3(0.0f, 30000.0f, 130000.0f) };

    float fov = 45.0f;
    float heightScale = 0.1f;
    float widthScale = 1.0f;

public:
    ScenePhase1(ApplicationBase* app);
    virtual ~ScenePhase1();

    virtual void Start() override;
    virtual void Update(float dt) override;
    virtual void Render() override;

    virtual void OnImGuiRender() override;

    virtual void OnScroll(double xoffset, double yoffset) override;
};

#endif // !SCENE_PHASE_1
