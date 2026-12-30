#ifndef SCENE_PHASE_0_H
#define SCENE_PHASE_0_H

#include <glad/glad.h>
#include <memory>
#include "Scene/Scene.h"
#include "Application/ApplicationBase.h"
#include "Shader.h"
#include "Buffers/VAO.h"
#include "Buffers/VBO.h"
#include "Buffers/EBO.h"
#include "Camera/Camera.h"

class ScenePhase0 : public Scene
{
private:
    GLfloat vertexData[24] {
        -0.5f, 0.0f, -0.5f, 1.0f, 0.0f, 0.0f,
        -0.5f, 0.0f,  0.5f, 0.0f, 0.0f, 1.0f,
         0.5f, 0.0f, -0.5f, 0.0f, 1.0f, 0.0f,
         0.5f, 0.0f,  0.5f, 1.0f, 1.0f, 1.0f
    };

    GLuint indices[6] { 0, 1, 2, 2, 1, 3 };
    float fov = 45.0f;
    float scaleFactor = 1.0f;

    Shader* shaderPtr = nullptr;

    std::unique_ptr<VAO<GLfloat>> VAOPtr;
    std::unique_ptr<VBO<GLfloat>> VBOPtr;
    std::unique_ptr<EBO<GLuint>> EBOPtr;

    Camera camera{ glm::vec3(0.0f, 1.0f, 2.0f) };

public:
    ScenePhase0(ApplicationBase* app);
    virtual ~ScenePhase0();

    virtual void Start() override {};
    virtual void Update(float dt) override;
    virtual void Render() override;

    virtual void OnImGuiRender() override;

    virtual void OnScroll(double xoffset, double yoffset) override;
};

#endif // !SCENE_PHASE_0_H
