/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : Model.cpp
Description : Loads and draws geometry
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#include "Model.h"

#include <tiny_obj_loader.h>
#include <cstddef>
#include <vector>

// Clean up anything still loaded
Model::~Model()
{
    Shutdown();
}

// Read the model and send its triangles to OpenGL
bool Model::Initialise(const char* szFilename)
{
    Shutdown();
    tinyobj::ObjReaderConfig config;
    config.triangulate = true;
    config.vertex_color = false;
    tinyobj::ObjReader reader;
    if (!reader.ParseFromFile(szFilename, config))
    {
        return false;
    }

    std::vector<VertexStandard> aVertices;
    const tinyobj::attrib_t& rAttributes = reader.GetAttrib();
    for (const tinyobj::shape_t& rShape : reader.GetShapes())
    {
        for (const tinyobj::index_t& rIndex : rShape.mesh.indices)
        {
            // position, UV and normal each have their own index in the file
            const size_t uiPosition = static_cast<size_t>(rIndex.vertex_index) * 3;
            const size_t uiTexCoord = static_cast<size_t>(rIndex.texcoord_index) * 2;
            const size_t uiNormal = static_cast<size_t>(rIndex.normal_index) * 3;

            VertexStandard vertex;
            vertex.v3Position = glm::vec3(rAttributes.vertices[uiPosition],
                rAttributes.vertices[uiPosition + 1], rAttributes.vertices[uiPosition + 2]);
            vertex.v2TexCoords = glm::vec2(rAttributes.texcoords[uiTexCoord],
                rAttributes.texcoords[uiTexCoord + 1]);
            vertex.v3Normal = glm::vec3(rAttributes.normals[uiNormal],
                rAttributes.normals[uiNormal + 1], rAttributes.normals[uiNormal + 2]);
            aVertices.push_back(vertex);
        }
    }

    glm::vec3 v3Minimum = aVertices.front().v3Position;
    // the model isn't centred on zero, need its centre to place it properly
    glm::vec3 v3Maximum = v3Minimum;
    for (const VertexStandard& rVertex : aVertices)
    {
        v3Minimum = glm::min(v3Minimum, rVertex.v3Position);
        v3Maximum = glm::max(v3Maximum, rVertex.v3Position);
    }
    m_v3Centre = (v3Minimum + v3Maximum) * 0.5f;
    m_v3Size = v3Maximum - v3Minimum;
    m_iVertexCount = static_cast<GLsizei>(aVertices.size());
    UploadVertices(aVertices);
    return m_uiVAO != 0 && m_uiVBO != 0;
}

// The floor uses the same vertex layout as the loaded models
bool Model::InitialisePlane(float fWidth, float fDepth, float fTileSize)
{
    Shutdown();
    const float fHalfWidth = fWidth * 0.5f;
    const float fHalfDepth = fDepth * 0.5f;
    const float fTilesX = fWidth / fTileSize;
    const float fTilesZ = fDepth / fTileSize;
    const std::vector<VertexStandard> aVertices =
    {
        { {-fHalfWidth, 0.0f, -fHalfDepth}, {0.0f, 0.0f}, {0.0f, 1.0f, 0.0f} },
        { {-fHalfWidth, 0.0f,  fHalfDepth}, {0.0f, fTilesZ}, {0.0f, 1.0f, 0.0f} },
        { { fHalfWidth, 0.0f,  fHalfDepth}, {fTilesX, fTilesZ}, {0.0f, 1.0f, 0.0f} },
        { {-fHalfWidth, 0.0f, -fHalfDepth}, {0.0f, 0.0f}, {0.0f, 1.0f, 0.0f} },
        { { fHalfWidth, 0.0f,  fHalfDepth}, {fTilesX, fTilesZ}, {0.0f, 1.0f, 0.0f} },
        { { fHalfWidth, 0.0f, -fHalfDepth}, {fTilesX, 0.0f}, {0.0f, 1.0f, 0.0f} }
    };
    m_v3Centre = glm::vec3(0.0f);
    m_v3Size = glm::vec3(fWidth, 0.0f, fDepth);
    m_iVertexCount = static_cast<GLsizei>(aVertices.size());
    UploadVertices(aVertices);
    return m_uiVAO != 0 && m_uiVBO != 0;
}

// Send the vertices across and tell OpenGL how they're laid out
void Model::UploadVertices(const std::vector<VertexStandard>& raVertices)
{
    glGenVertexArrays(1, &m_uiVAO);
    glGenBuffers(1, &m_uiVBO);
    glBindVertexArray(m_uiVAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_uiVBO);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(raVertices.size() * sizeof(VertexStandard)),
        raVertices.data(), GL_STATIC_DRAW);

    // use offsetof rather than guessing where each value starts
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(VertexStandard),
        reinterpret_cast<const void*>(offsetof(VertexStandard, v3Position)));
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(VertexStandard),
        reinterpret_cast<const void*>(offsetof(VertexStandard, v2TexCoords)));
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, sizeof(VertexStandard),
        reinterpret_cast<const void*>(offsetof(VertexStandard, v3Normal)));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glEnableVertexAttribArray(2);
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

// Draw the loaded mesh
void Model::Draw() const
{
    glBindVertexArray(m_uiVAO);
    glDrawArrays(GL_TRIANGLES, 0, m_iVertexCount);
    glBindVertexArray(0);
}

// Delete the mesh data, zero the handles so doing this twice is safe
void Model::Shutdown()
{
    if (m_uiInstanceVBO != 0)
    {
        glDeleteBuffers(1, &m_uiInstanceVBO);
        m_uiInstanceVBO = 0;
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
    m_iVertexCount = 0;
    m_iInstanceCount = 0;
}

// the centre used when placing the model
const glm::vec3& Model::GetCentre() const
{
    return m_v3Centre;
}

// Get the model's dimensions so its scene size can be worked out
const glm::vec3& Model::GetSize() const
{
    return m_v3Size;
}

// Each matrix takes four attribute slots, one for each column
bool Model::InitialiseInstances(const std::vector<glm::mat4>& raMatrices)
{
    if (m_uiInstanceVBO != 0)
    {
        glDeleteBuffers(1, &m_uiInstanceVBO);
    }
    glGenBuffers(1, &m_uiInstanceVBO);
    glBindVertexArray(m_uiVAO);
    glBindBuffer(GL_ARRAY_BUFFER, m_uiInstanceVBO);
    glBufferData(GL_ARRAY_BUFFER, static_cast<GLsizeiptr>(raMatrices.size() * sizeof(glm::mat4)),
        raMatrices.data(), GL_STATIC_DRAW);
    for (GLuint uiColumn = 0; uiColumn < 4; ++uiColumn)
    {
        glVertexAttribPointer(INSTANCE_MATRIX_LOCATION + uiColumn, 4, GL_FLOAT, GL_FALSE,
            sizeof(glm::mat4), reinterpret_cast<const void*>(uiColumn * sizeof(glm::vec4)));
        glEnableVertexAttribArray(INSTANCE_MATRIX_LOCATION + uiColumn);
        // move to the next matrix once per instance, not once per vertex
        glVertexAttribDivisor(INSTANCE_MATRIX_LOCATION + uiColumn, 1);
    }
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    m_iInstanceCount = static_cast<GLsizei>(raMatrices.size());
    return m_uiInstanceVBO != 0;
}

// Draw the copies using the matrices already uploaded
void Model::DrawInstanced() const
{
    glBindVertexArray(m_uiVAO);
    glDrawArraysInstanced(GL_TRIANGLES, 0, m_iVertexCount, m_iInstanceCount);
    glBindVertexArray(0);
}

// The startup message reports the count actually uploaded
GLsizei Model::GetInstanceCount() const
{
    return m_iInstanceCount;
}
