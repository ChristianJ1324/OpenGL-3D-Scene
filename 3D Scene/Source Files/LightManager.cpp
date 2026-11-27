/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : LightManager.cpp
Description : Keeps the light settings in one place
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#include "LightManager.h"
#include "Camera.h"

#include <cmath>
#include <string>
#include <glm/gtc/type_ptr.hpp>

// work out the cone cosines once, ready for the shader's dot product
void LightManager::Initialise()
{
    m_directionalLight.v3Direction = glm::normalize(m_directionalLight.v3Direction);
    m_spotLight.fInnerCos = std::cos(glm::radians(SPOT_INNER_ANGLE));
    m_spotLight.fOuterCos = std::cos(glm::radians(SPOT_OUTER_ANGLE));
}

// The torch follows the camera, including when it is orbiting
void LightManager::Update(const Camera& rCamera)
{
    if (m_bSpotEnabled)
    {
        m_spotLight.v3Position = rCamera.GetPosition();
        m_spotLight.v3Direction = rCamera.GetForward();
    }
}

// Save the uniform locations once for each material
LightManager::ShaderUniforms LightManager::GetUniformLocations(GLuint uiProgram) const
{
    ShaderUniforms uniforms;
    uniforms.iAmbientColour = glGetUniformLocation(uiProgram, "uAmbientColour");
    uniforms.iAmbientStrength = glGetUniformLocation(uiProgram, "uAmbientStrength");
    uniforms.iPointLightCount = glGetUniformLocation(uiProgram, "uPointLightCount");
    uniforms.iDirectionalEnabled = glGetUniformLocation(uiProgram, "uDirectionalEnabled");
    uniforms.iSpotEnabled = glGetUniformLocation(uiProgram, "uSpotEnabled");
    for (int iLight = 0; iLight < POINT_LIGHT_COUNT; ++iLight)
    {
        const std::string strLight = "uPointLights[" + std::to_string(iLight) + "].";
        PointUniforms& rPoint = uniforms.aPointLights[iLight];
        rPoint.iPosition = glGetUniformLocation(uiProgram, (strLight + "position").c_str());
        rPoint.iColour = glGetUniformLocation(uiProgram, (strLight + "colour").c_str());
        rPoint.iDiffuseStrength = glGetUniformLocation(uiProgram, (strLight + "diffuseStrength").c_str());
        rPoint.iSpecularStrength = glGetUniformLocation(uiProgram, (strLight + "specularStrength").c_str());
        rPoint.iConstant = glGetUniformLocation(uiProgram, (strLight + "constant").c_str());
        rPoint.iLinear = glGetUniformLocation(uiProgram, (strLight + "linear").c_str());
        rPoint.iQuadratic = glGetUniformLocation(uiProgram, (strLight + "quadratic").c_str());
    }
    uniforms.directional.iDirection = glGetUniformLocation(uiProgram, "uDirectionalLight.direction");
    uniforms.directional.iColour = glGetUniformLocation(uiProgram, "uDirectionalLight.colour");
    uniforms.directional.iDiffuseStrength = glGetUniformLocation(uiProgram, "uDirectionalLight.diffuseStrength");
    uniforms.directional.iSpecularStrength = glGetUniformLocation(uiProgram, "uDirectionalLight.specularStrength");
    uniforms.spot.iPosition = glGetUniformLocation(uiProgram, "uSpotLight.position");
    uniforms.spot.iDirection = glGetUniformLocation(uiProgram, "uSpotLight.direction");
    uniforms.spot.iColour = glGetUniformLocation(uiProgram, "uSpotLight.colour");
    uniforms.spot.iDiffuseStrength = glGetUniformLocation(uiProgram, "uSpotLight.diffuseStrength");
    uniforms.spot.iSpecularStrength = glGetUniformLocation(uiProgram, "uSpotLight.specularStrength");
    uniforms.spot.iInnerCos = glGetUniformLocation(uiProgram, "uSpotLight.innerCos");
    uniforms.spot.iOuterCos = glGetUniformLocation(uiProgram, "uSpotLight.outerCos");
    return uniforms;
}

// Send the active lights to the material's shader
void LightManager::Bind(const ShaderUniforms& rUniforms) const
{
    glUniform3fv(rUniforms.iAmbientColour, 1, glm::value_ptr(m_v3AmbientColour));
    glUniform1f(rUniforms.iAmbientStrength, m_fAmbientStrength);
    glUniform1i(rUniforms.iPointLightCount, m_bPointLightsEnabled ? POINT_LIGHT_COUNT : 0);
    glUniform1i(rUniforms.iDirectionalEnabled, m_bDirectionalEnabled ? GL_TRUE : GL_FALSE);
    glUniform1i(rUniforms.iSpotEnabled, m_bSpotEnabled ? GL_TRUE : GL_FALSE);
    // the flags still need sending, but a switched-off group doesn't need its properties uploaded
    if (m_bPointLightsEnabled)
    {
        for (int iLight = 0; iLight < POINT_LIGHT_COUNT; ++iLight)
        {
            const PointLight& rLight = m_aPointLights[iLight];
            const PointUniforms& rPoint = rUniforms.aPointLights[iLight];
            glUniform3fv(rPoint.iPosition, 1, glm::value_ptr(rLight.v3Position));
            glUniform3fv(rPoint.iColour, 1, glm::value_ptr(rLight.v3Colour));
            glUniform1f(rPoint.iDiffuseStrength, rLight.fDiffuseStrength);
            glUniform1f(rPoint.iSpecularStrength, rLight.fSpecularStrength);
            glUniform1f(rPoint.iConstant, rLight.fConstant);
            glUniform1f(rPoint.iLinear, rLight.fLinear);
            glUniform1f(rPoint.iQuadratic, rLight.fQuadratic);
        }
    }
    if (m_bDirectionalEnabled)
    {
        glUniform3fv(rUniforms.directional.iDirection, 1, glm::value_ptr(m_directionalLight.v3Direction));
        glUniform3fv(rUniforms.directional.iColour, 1, glm::value_ptr(m_directionalLight.v3Colour));
        glUniform1f(rUniforms.directional.iDiffuseStrength, m_directionalLight.fDiffuseStrength);
        glUniform1f(rUniforms.directional.iSpecularStrength, m_directionalLight.fSpecularStrength);
    }
    if (m_bSpotEnabled)
    {
        glUniform3fv(rUniforms.spot.iPosition, 1, glm::value_ptr(m_spotLight.v3Position));
        glUniform3fv(rUniforms.spot.iDirection, 1, glm::value_ptr(m_spotLight.v3Direction));
        glUniform3fv(rUniforms.spot.iColour, 1, glm::value_ptr(m_spotLight.v3Colour));
        glUniform1f(rUniforms.spot.iDiffuseStrength, m_spotLight.fDiffuseStrength);
        glUniform1f(rUniforms.spot.iSpecularStrength, m_spotLight.fSpecularStrength);
        glUniform1f(rUniforms.spot.iInnerCos, m_spotLight.fInnerCos);
        glUniform1f(rUniforms.spot.iOuterCos, m_spotLight.fOuterCos);
    }
}

// The marker uses the same position and colour as its light
const PointLight& LightManager::GetPointLight(int iIndex) const
{
    return m_aPointLights[iIndex];
}

// Hide the markers along with their light group
bool LightManager::ArePointLightsEnabled() const
{
    return m_bPointLightsEnabled;
}

// Both point lights switch together
void LightManager::TogglePointLights()
{
    m_bPointLightsEnabled = !m_bPointLightsEnabled;
}

// Switch the sun contribution
void LightManager::ToggleDirectionalLight()
{
    m_bDirectionalEnabled = !m_bDirectionalEnabled;
}

// Switch the camera torch
void LightManager::ToggleSpotLight()
{
    m_bSpotEnabled = !m_bSpotEnabled;
}
