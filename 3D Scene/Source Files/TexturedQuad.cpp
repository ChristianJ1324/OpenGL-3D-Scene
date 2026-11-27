/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : TexturedQuad.cpp
Description : Textured quad mesh setup and the MVP matrix transformations
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#include "TexturedQuad.h"

#include "ShaderLoader.h"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// Clean up the quad if the app closes
TexturedQuad::~TexturedQuad()
{
    Shutdown();
}

// Build one general quad so the new examples can all use the same geometry
bool TexturedQuad::Initialise(
    const char* szVertexShaderFilename,
    const char* szFragmentShaderFilename)
{
    Shutdown();

    // Each corner stores its position colour and texture coordinates
    const float aVertices[] =
    {
        // Top Left
        -0.5f,  0.5f, 0.0f,  1.0f, 1.0f, 1.0f,  0.0f, 1.0f,
        // Bottom Left
        -0.5f, -0.5f, 0.0f,  1.0f, 1.0f, 1.0f,  0.0f, 0.0f,
        // Bottom Right
         0.5f, -0.5f, 0.0f,  1.0f, 1.0f, 1.0f,  1.0f, 0.0f,
        // Top Right
         0.5f,  0.5f, 0.0f,  1.0f, 1.0f, 1.0f,  1.0f, 1.0f
    };

    // Two triangles to make the quad
    const GLuint aIndices[] =
    {
        0, 1, 2,
        0, 2, 3
    };

    // Every exampl uses this shader pair
    m_uiShaderProgram = ShaderLoader::CreateProgram(
        szVertexShaderFilename,
        szFragmentShaderFilename);

    if (m_uiShaderProgram == 0)
    {
        return false;
    }

    // Save these uniform locations instead of looking them up again for every draw
    m_iProjectionLocation = glGetUniformLocation(m_uiShaderProgram, "uProjection");
    m_iViewLocation = glGetUniformLocation(m_uiShaderProgram, "uView");
    m_iModelLocation = glGetUniformLocation(m_uiShaderProgram, "uModel");
    m_iTextureALocation = glGetUniformLocation(m_uiShaderProgram, "uTextureA");
    m_iTextureBLocation = glGetUniformLocation(m_uiShaderProgram, "uTextureB");
    m_iMixRatioLocation = glGetUniformLocation(m_uiShaderProgram, "uMixRatio");
    m_iUseSecondTextureLocation = glGetUniformLocation(m_uiShaderProgram, "uUseSecondTexture");
    m_iUVScaleLocation = glGetUniformLocation(m_uiShaderProgram, "uUVScale");
    m_iUVOffsetLocation = glGetUniformLocation(m_uiShaderProgram, "uUVOffset");
    m_iFlipHorizontalLocation = glGetUniformLocation(m_uiShaderProgram, "uFlipHorizontal");

    // Store one VAO so every example can draw the same quad
    glGenVertexArrays(1, &m_uiVertexArray);
    glGenBuffers(1, &m_uiVertexBuffer);
    glGenBuffers(1, &m_uiIndexBuffer);

    glBindVertexArray(m_uiVertexArray);

    glBindBuffer(GL_ARRAY_BUFFER, m_uiVertexBuffer);
    glBufferData(
        GL_ARRAY_BUFFER,
        sizeof(aVertices),
        aVertices,
        GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_uiIndexBuffer);
    glBufferData(
        GL_ELEMENT_ARRAY_BUFFER,
        sizeof(aIndices),
        aIndices,
        GL_STATIC_DRAW);

    const GLsizei iStride = 8 * sizeof(float);

    // Position comes first
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, iStride, reinterpret_cast<void*>(0));
    glEnableVertexAttribArray(0);

    // Colour comes next (even though the texture provides the colour)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, iStride, reinterpret_cast<void*>(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Texture coordinates come last
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, iStride, reinterpret_cast<void*>(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
    return true;
}

// Make the model matrix that places the quad in the scene
glm::mat4 TexturedQuad::CreateModelMatrix(
    const glm::vec3& rv3Position,
    const glm::vec3& rv3Scale,
    float fRotationAngle) const
{
    glm::mat4 matTranslate = glm::translate(glm::mat4(1.0f), rv3Position);
    glm::mat4 matRotate = glm::rotate(glm::mat4(1.0f), fRotationAngle, glm::vec3(0.0f, 0.0f, 1.0f));
    glm::mat4 matScale = glm::scale(glm::mat4(1.0f), rv3Scale);

    // Scale first then rotate and move it into place
    return matTranslate * matRotate * matScale;
}

// Draw one texture example
void TexturedQuad::Draw(
    const glm::mat4& rmatProjection,
    const glm::mat4& rmatView,
    const glm::vec3& rv3Position,
    const glm::vec3& rv3Scale,
    float fRotationAngle,
    GLuint uiTextureA,
    GLuint uiTextureB,
    float fMixRatio,
    const glm::vec2& rv2UVScale,
    const glm::vec2& rv2UVOffset,
    bool bFlipHorizontal) const
{
    glUseProgram(m_uiShaderProgram);

    // Give this example its own position and size
    glm::mat4 matModel = CreateModelMatrix(rv3Position, rv3Scale, fRotationAngle);

    // Pass the model view and projection matrices into the shader
    glUniformMatrix4fv(m_iProjectionLocation, 1, GL_FALSE, glm::value_ptr(rmatProjection));
    glUniformMatrix4fv(m_iViewLocation, 1, GL_FALSE, glm::value_ptr(rmatView));
    glUniformMatrix4fv(m_iModelLocation, 1, GL_FALSE, glm::value_ptr(matModel));

    // The first image always uses slot zero
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, uiTextureA);
    glUniform1i(m_iTextureALocation, 0);

    // Only the mix example needs slot one
    if (uiTextureB != 0)
    {
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, uiTextureB);
        glUniform1i(m_iTextureBLocation, 1);
        glUniform1i(m_iUseSecondTextureLocation, 1);
        glUniform1f(m_iMixRatioLocation, fMixRatio);
    }
    else
    {
        glUniform1i(m_iUseSecondTextureLocation, 0);
    }

    // These uniforms handle tiling the spritesheet frames and the horizontal flip
    glUniform2f(m_iUVScaleLocation, rv2UVScale.x, rv2UVScale.y);
    glUniform2f(m_iUVOffsetLocation, rv2UVOffset.x, rv2UVOffset.y);
    glUniform1i(m_iFlipHorizontalLocation, bFlipHorizontal ? 1 : 0);

    // Draw the two triangles
    glBindVertexArray(m_uiVertexArray);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);

    glUseProgram(0);
}

// Delete the shared quad data
void TexturedQuad::Shutdown()
{
    if (m_uiIndexBuffer != 0)
    {
        glDeleteBuffers(1, &m_uiIndexBuffer);
        m_uiIndexBuffer = 0;
    }

    if (m_uiVertexBuffer != 0)
    {
        glDeleteBuffers(1, &m_uiVertexBuffer);
        m_uiVertexBuffer = 0;
    }

    if (m_uiVertexArray != 0)
    {
        glDeleteVertexArrays(1, &m_uiVertexArray);
        m_uiVertexArray = 0;
    }

    if (m_uiShaderProgram != 0)
    {
        glDeleteProgram(m_uiShaderProgram);
        m_uiShaderProgram = 0;
    }
}