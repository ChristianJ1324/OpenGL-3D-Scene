/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : TexturedQuad.h
Description : Reusable textured quad mesh and the shader rendering
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#pragma once
#include <glew.h>
#include <glm/glm.hpp>

// Textured quad replaces the hexagon specific renderer with a shape that can be used by all the new examples
class TexturedQuad
{
public:
    TexturedQuad() = default;
    ~TexturedQuad();

    bool Initialise(
        const char* szVertexShaderFilename,
        const char* szFragmentShaderFilename);

    void Draw(
        const glm::mat4& rmatProjection,
        const glm::mat4& rmatView,
        const glm::vec3& rv3Position,
        const glm::vec3& rv3Scale,
        float fRotationAngle,
        GLuint uiTextureA,
        GLuint uiTextureB = 0,
        float fMixRatio = 0.0f,
        const glm::vec2& rv2UVScale = glm::vec2(1.0f, 1.0f),
        const glm::vec2& rv2UVOffset = glm::vec2(0.0f, 0.0f),
        bool bFlipHorizontal = false) const;

    void Shutdown();

private:
    // model matrix for one quad
    glm::mat4 CreateModelMatrix(
        const glm::vec3& rv3Position,
        const glm::vec3& rv3Scale,
        float fRotationAngle) const;

    // GPU data for the shared textured quad and shader
    GLuint m_uiVertexArray = 0;
    GLuint m_uiVertexBuffer = 0;
    GLuint m_uiIndexBuffer = 0;
    GLuint m_uiShaderProgram = 0;

    // Keep the shader locations here so we only find them once
    GLint m_iProjectionLocation = -1;
    GLint m_iViewLocation = -1;
    GLint m_iModelLocation = -1;
    GLint m_iTextureALocation = -1;
    GLint m_iTextureBLocation = -1;
    GLint m_iMixRatioLocation = -1;
    GLint m_iUseSecondTextureLocation = -1;
    GLint m_iUVScaleLocation = -1;
    GLint m_iUVOffsetLocation = -1;
    GLint m_iFlipHorizontalLocation = -1;
};