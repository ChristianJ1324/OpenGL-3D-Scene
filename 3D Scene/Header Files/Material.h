/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : Material.h
Description : Model textures and shaders
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#pragma once

#include <glew.h>
#include <glm/glm.hpp>
#include "LightManager.h"

class Camera;

// which shader and textures to use when drawing a model
class Material
{
public:
    Material() = default;
    ~Material();
    Material(const Material&) = delete;
    Material& operator=(const Material&) = delete;

    bool Initialise(const char* szVertexShader, const char* szFragmentShader);
    void SetDiffuseTexture(GLuint uiTexture);
    void SetCubemap(GLuint uiCubemap);
    void SetReflectionMap(GLuint uiTexture);
    void SetLightManager(const LightManager& rLightManager);
    void SetShininess(float fShininess);
    void SetColour(const glm::vec3& rv3Colour);
    void Bind(const Camera& rCamera, const glm::mat4& rmatModel) const;
    void Shutdown();

private:
    GLuint m_uiShaderProgram = 0;
    GLuint m_uiDiffuseTexture = 0;
    GLuint m_uiCubemap = 0;
    GLuint m_uiReflectionMap = 0;
    GLint m_iCameraPositionLocation = -1;
    GLint m_iModelLocation = -1;
    GLint m_iViewLocation = -1;
    GLint m_iProjectionLocation = -1;
    GLint m_iColourLocation = -1;
    GLint m_iShininessLocation = -1;
    const LightManager* m_pLightManager = nullptr;
    LightManager::ShaderUniforms m_lightUniforms;
    float m_fShininess = 32.0f;
    glm::vec3 m_v3Colour = glm::vec3(1.0f);
};
