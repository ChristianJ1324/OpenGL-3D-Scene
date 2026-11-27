/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : LightManager.h
Description : Holds the current light settings
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#pragma once

#include <array>
#include <glew.h>
#include <glm/glm.hpp>

class Camera;

// These match the light structures in BlinnPhong.frag
struct PointLight
{
    glm::vec3 v3Position = glm::vec3(0.0f);
    glm::vec3 v3Colour = glm::vec3(1.0f);
    float fDiffuseStrength = 1.0f;
    float fSpecularStrength = 0.4f;
    float fConstant = 1.0f;
    float fLinear = 0.045f;
    float fQuadratic = 0.0075f;
};

struct DirectionalLight
{
    glm::vec3 v3Direction = glm::vec3(0.35f, -1.0f, -0.2f);
    glm::vec3 v3Colour = glm::vec3(1.0f, 0.95f, 0.9f);
    float fDiffuseStrength = 0.25f;
    float fSpecularStrength = 0.05f;
};

struct SpotLight
{
    glm::vec3 v3Position = glm::vec3(0.0f);
    glm::vec3 v3Direction = glm::vec3(0.0f, 0.0f, -1.0f);
    glm::vec3 v3Colour = glm::vec3(1.0f);
    float fDiffuseStrength = 0.4f;
    float fSpecularStrength = 0.25f;
    float fInnerCos = 1.0f;
    float fOuterCos = 0.0f;
};

// light settings live here, each material remembers where to send them
class LightManager
{
public:
    static constexpr int MAX_POINT_LIGHTS = 8;
    static constexpr int POINT_LIGHT_COUNT = 2;

    struct PointUniforms
    {
        GLint iPosition = -1;
        GLint iColour = -1;
        GLint iDiffuseStrength = -1;
        GLint iSpecularStrength = -1;
        GLint iConstant = -1;
        GLint iLinear = -1;
        GLint iQuadratic = -1;
    };

    struct DirectionalUniforms
    {
        GLint iDirection = -1;
        GLint iColour = -1;
        GLint iDiffuseStrength = -1;
        GLint iSpecularStrength = -1;
    };

    struct SpotUniforms
    {
        GLint iPosition = -1;
        GLint iDirection = -1;
        GLint iColour = -1;
        GLint iDiffuseStrength = -1;
        GLint iSpecularStrength = -1;
        GLint iInnerCos = -1;
        GLint iOuterCos = -1;
    };

    struct ShaderUniforms
    {
        std::array<PointUniforms, MAX_POINT_LIGHTS> aPointLights;
        DirectionalUniforms directional;
        SpotUniforms spot;
        GLint iAmbientColour = -1;
        GLint iAmbientStrength = -1;
        GLint iPointLightCount = -1;
        GLint iDirectionalEnabled = -1;
        GLint iSpotEnabled = -1;
    };

    void Initialise();
    void Update(const Camera& rCamera);
    ShaderUniforms GetUniformLocations(GLuint uiProgram) const;
    void Bind(const ShaderUniforms& rUniforms) const;
    const PointLight& GetPointLight(int iIndex) const;
    bool ArePointLightsEnabled() const;
    void TogglePointLights();
    void ToggleDirectionalLight();
    void ToggleSpotLight();

private:
    static constexpr float SPOT_INNER_ANGLE = 12.5f;
    static constexpr float SPOT_OUTER_ANGLE = 20.0f;
    std::array<PointLight, MAX_POINT_LIGHTS> m_aPointLights =
    {{
        { glm::vec3(-7.0f, 5.0f, 2.0f), glm::vec3(1.0f, 0.12f, 0.05f),
            1.4f, 0.4f, 1.0f, 0.045f, 0.0075f },
        { glm::vec3(7.0f, 4.0f, -2.0f), glm::vec3(0.05f, 0.25f, 1.0f),
            1.6f, 0.5f, 1.0f, 0.07f, 0.017f }
    }};
    DirectionalLight m_directionalLight;
    SpotLight m_spotLight;
    glm::vec3 m_v3AmbientColour = glm::vec3(1.0f);
    float m_fAmbientStrength = 0.15f;
    bool m_bPointLightsEnabled = true;
    bool m_bDirectionalEnabled = true;
    bool m_bSpotEnabled = true;
};
