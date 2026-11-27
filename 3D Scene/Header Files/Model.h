/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : Model.h
Description : Loads geometry
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#pragma once

#include <glew.h>
#include <glm/glm.hpp>
#include <vector>

// keep this order the same as the shader inputs
struct VertexStandard
{
    glm::vec3 v3Position;
    glm::vec2 v2TexCoords;
    glm::vec3 v3Normal;
};

// load the mesh once, then reuse it for each object
class Model
{
public:
    Model() = default;
    ~Model();
    Model(const Model&) = delete;
    Model& operator=(const Model&) = delete;

    bool Initialise(const char* szFilename);
    bool InitialisePlane(float fWidth, float fDepth, float fTileSize);
    void Draw() const;
    void Shutdown();
    const glm::vec3& GetCentre() const;
    const glm::vec3& GetSize() const;
    bool InitialiseInstances(const std::vector<glm::mat4>& raMatrices);
    void DrawInstanced() const;
    GLsizei GetInstanceCount() const;

private:
    static constexpr GLuint INSTANCE_MATRIX_LOCATION = 3;
    void UploadVertices(const std::vector<VertexStandard>& raVertices);
    GLuint m_uiVAO = 0;
    GLuint m_uiVBO = 0;
    GLsizei m_iVertexCount = 0;
    glm::vec3 m_v3Centre = glm::vec3(0.0f);
    glm::vec3 m_v3Size = glm::vec3(0.0f);
    GLuint m_uiInstanceVBO = 0;
    GLsizei m_iInstanceCount = 0;
};
