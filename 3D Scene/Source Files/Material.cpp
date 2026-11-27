/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : Material.cpp
Description : Applies model textures and shaders
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#include "Material.h"
#include "Camera.h"
#include "ShaderLoader.h"

#include <glm/gtc/type_ptr.hpp>

// Clean up the shader
Material::~Material()
{
    Shutdown();
}

// Load the shader and save the locations it needs
bool Material::Initialise(const char* szVertexShader, const char* szFragmentShader)
{
    Shutdown();
    m_uiShaderProgram = ShaderLoader::CreateProgram(szVertexShader, szFragmentShader);
    if (m_uiShaderProgram == 0)
    {
        return false;
    }

    m_iModelLocation = glGetUniformLocation(m_uiShaderProgram, "uModel");
    m_iViewLocation = glGetUniformLocation(m_uiShaderProgram, "uView");
    m_iProjectionLocation = glGetUniformLocation(m_uiShaderProgram, "uProjection");
    m_iCameraPositionLocation = glGetUniformLocation(m_uiShaderProgram, "uCameraPosition");
    m_iColourLocation = glGetUniformLocation(m_uiShaderProgram, "uColour");
    // not every shader uses every uniform, -1 is fine here
    glUseProgram(m_uiShaderProgram);
    glUniform1i(glGetUniformLocation(m_uiShaderProgram, "uDiffuse"), 0);
    glUniform1i(glGetUniformLocation(m_uiShaderProgram, "uSkybox"), 1);
    glUniform1i(glGetUniformLocation(m_uiShaderProgram, "uReflectionMap"), 2);
    glUseProgram(0);
    return true;
}

// swap to another texture that's already loaded
void Material::SetDiffuseTexture(GLuint uiTexture)
{
    m_uiDiffuseTexture = uiTexture;
}

// Use the same sky texture as the background
void Material::SetCubemap(GLuint uiCubemap)
{
    m_uiCubemap = uiCubemap;
}

// this map decides which parts should be reflective
void Material::SetReflectionMap(GLuint uiTexture)
{
    m_uiReflectionMap = uiTexture;
}

// Save where this material's shader expects the light settings
void Material::SetLightManager(const LightManager& rLightManager)
{
    m_pLightManager = &rLightManager;
    m_lightUniforms = rLightManager.GetUniformLocations(m_uiShaderProgram);
    m_iShininessLocation = glGetUniformLocation(m_uiShaderProgram, "uShininess");
}

// A wider highlight comes from a lower shininess value
void Material::SetShininess(float fShininess)
{
    m_fShininess = fShininess;
}

// Set the plain colour used by a light marker
void Material::SetColour(const glm::vec3& rv3Colour)
{
    m_v3Colour = rv3Colour;
}

// Set up the shader and textures before drawing
void Material::Bind(const Camera& rCamera, const glm::mat4& rmatModel) const
{
    glUseProgram(m_uiShaderProgram);
    glUniformMatrix4fv(m_iModelLocation, 1, GL_FALSE, glm::value_ptr(rmatModel));
    glUniformMatrix4fv(m_iViewLocation, 1, GL_FALSE, glm::value_ptr(rCamera.GetViewMatrix()));
    glUniformMatrix4fv(m_iProjectionLocation, 1, GL_FALSE, glm::value_ptr(rCamera.GetProjectionMatrix()));
    glUniform3fv(m_iCameraPositionLocation, 1, glm::value_ptr(rCamera.GetPosition()));
    if (m_iColourLocation >= 0)
    {
        glUniform3fv(m_iColourLocation, 1, glm::value_ptr(m_v3Colour));
    }
    // keep the model texture slots the same: texture 0, sky 1, map 2
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, m_uiDiffuseTexture);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_uiCubemap);
    glActiveTexture(GL_TEXTURE2);
    glBindTexture(GL_TEXTURE_2D, m_uiReflectionMap);

    if (m_pLightManager != nullptr)
    {
        m_pLightManager->Bind(m_lightUniforms);
        glUniform1f(m_iShininessLocation, m_fShininess);
    }
}

// don't delete the textures here, other models can still be using them
void Material::Shutdown()
{
    if (m_uiShaderProgram != 0)
    {
        glDeleteProgram(m_uiShaderProgram);
        m_uiShaderProgram = 0;
    }
    m_uiDiffuseTexture = 0;
    m_uiCubemap = 0;
    m_uiReflectionMap = 0;
    m_pLightManager = nullptr;
    m_lightUniforms = LightManager::ShaderUniforms{};
    m_iColourLocation = -1;
    m_iShininessLocation = -1;
}
