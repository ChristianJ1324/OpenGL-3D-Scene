/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : Skybox.cpp
Description : Loads and draws the skybox
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#include "Skybox.h"
#include "Camera.h"
#include "ShaderLoader.h"
#include "TextureLoader.h"

#include <glm/gtc/type_ptr.hpp>

// Clean up the skybox
Skybox::~Skybox()
{
    Shutdown();
}

// Load the sky images and set up the cube
bool Skybox::Initialise(const std::array<const char*, 6>& raFacePaths,
    const char* szVertexShader, const char* szFragmentShader)
{
    Shutdown();
    m_uiShaderProgram = ShaderLoader::CreateProgram(szVertexShader, szFragmentShader);
    if (m_uiShaderProgram == 0)
    {
        return false;
    }
    m_uiCubemap = TextureLoader::LoadCubemap(raFacePaths);
    if (m_uiCubemap == 0)
    {
        return false;
    }
    CreateGeometry();
    m_iViewLocation = glGetUniformLocation(m_uiShaderProgram, "uView");
    m_iProjectionLocation = glGetUniformLocation(m_uiShaderProgram, "uProjection");
    glUseProgram(m_uiShaderProgram);
    glUniform1i(glGetUniformLocation(m_uiShaderProgram, "uSkybox"), 1);
    glUseProgram(0);
    return m_uiVAO != 0 && m_uiVBO != 0 && m_uiEBO != 0;
}

// half a unit each way makes a cube one unit across
// the faces point inwards because we're looking from inside it
void Skybox::CreateGeometry()
{
    glGenVertexArrays(1, &m_uiVAO);
    glGenBuffers(1, &m_uiVBO);
    glGenBuffers(1, &m_uiEBO);
    glBindVertexArray(m_uiVAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_uiVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(POSITIONS), POSITIONS, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_uiEBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(INDICES), INDICES, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

// Draw the sky behind the models
void Skybox::Draw(const Camera& rCamera) const
{
    glDepthFunc(GL_LEQUAL);
    glDepthMask(GL_FALSE);

    // leave out camera movement so the sky doesn't slide past us
    glUseProgram(m_uiShaderProgram);
    glUniformMatrix4fv(m_iViewLocation, 1, GL_FALSE, glm::value_ptr(glm::mat4(glm::mat3(rCamera.GetViewMatrix()))));
    glUniformMatrix4fv(m_iProjectionLocation, 1, GL_FALSE, glm::value_ptr(rCamera.GetProjectionMatrix()));
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_CUBE_MAP, m_uiCubemap);
    glBindVertexArray(m_uiVAO);
    glDrawElements(GL_TRIANGLES, INDEX_COUNT, GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);

    glDepthMask(GL_TRUE);
    glDepthFunc(GL_LESS);
}

// the reflections use this same sky texture
GLuint Skybox::GetCubemap() const
{
    return m_uiCubemap;
}

// Release the sky texture, shader and cube
void Skybox::Shutdown()
{
    if (m_uiShaderProgram != 0)
    {
        glDeleteProgram(m_uiShaderProgram);
        m_uiShaderProgram = 0;
    }
    TextureLoader::DeleteTexture(m_uiCubemap);
    if (m_uiEBO != 0)
    {
        glDeleteBuffers(1, &m_uiEBO);
        m_uiEBO = 0;
    }
    if (m_uiVBO != 0)
    {
        glDeleteBuffers(1, &m_uiVBO);
        m_uiVBO = 0;
    }
    if (m_uiVAO != 0)
    {
        glDeleteVertexArrays(1, &m_uiVAO);
        m_uiVAO = 0;
    }
}