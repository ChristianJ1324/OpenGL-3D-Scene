/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : Skybox.h
Description : Draws the skybox
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#pragma once

#include <array>
#include <glew.h>

class Camera;

// same sky texture for the background and the reflections
class Skybox
{
public:
    Skybox() = default;
    ~Skybox();
    Skybox(const Skybox&) = delete;
    Skybox& operator=(const Skybox&) = delete;

    bool Initialise(const std::array<const char*, 6>& raFacePaths,
        const char* szVertexShader, const char* szFragmentShader);
    void Draw(const Camera& rCamera) const;
    GLuint GetCubemap() const;
    void Shutdown();

private:
    void CreateGeometry();

    static constexpr float POSITIONS[] =
    {
        -0.5f, -0.5f, -0.5f,  0.5f, -0.5f, -0.5f,
         0.5f,  0.5f, -0.5f, -0.5f,  0.5f, -0.5f,
        -0.5f, -0.5f,  0.5f,  0.5f, -0.5f,  0.5f,
         0.5f,  0.5f,  0.5f, -0.5f,  0.5f,  0.5f
    };
    static constexpr GLuint INDICES[] =
    {
        0, 1, 2, 0, 2, 3,
        5, 4, 7, 5, 7, 6,
        4, 0, 3, 4, 3, 7,
        1, 5, 6, 1, 6, 2,
        4, 5, 1, 4, 1, 0,
        3, 2, 6, 3, 6, 7
    };
    static constexpr GLsizei INDEX_COUNT = static_cast<GLsizei>(sizeof(INDICES) / sizeof(INDICES[0]));

    GLuint m_uiVAO = 0;
    GLuint m_uiVBO = 0;
    GLuint m_uiEBO = 0;
    GLuint m_uiCubemap = 0;
    GLuint m_uiShaderProgram = 0;
    GLint m_iViewLocation = -1;
    GLint m_iProjectionLocation = -1;
};