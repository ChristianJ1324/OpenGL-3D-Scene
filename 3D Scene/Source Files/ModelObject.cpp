/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : ModelObject.cpp
Description : Moves and draws a model
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#include "ModelObject.h"
#include "Material.h"
#include "Model.h"

#include <glm/gtc/matrix_transform.hpp>

// remember the mesh and material rather than passing them in every frame
void ModelObject::Initialise(const Model& rModel, const Material& rMaterial)
{
    m_pModel = &rModel;
    m_pMaterial = &rMaterial;
}

// Set the object's position
void ModelObject::SetPosition(const glm::vec3& rv3Position)
{
    m_v3Position = rv3Position;
}

// the mouse camera uses this as the point to orbit around
const glm::vec3& ModelObject::GetPosition() const
{
    return m_v3Position;
}

// Apply the movement worked out from input
void ModelObject::Move(const glm::vec3& rv3Displacement)
{
    m_v3Position += rv3Displacement;
}

// Keep imported models at the size chosen for the scene
void ModelObject::SetScale(const glm::vec3& rv3Scale)
{
    m_v3Scale = rv3Scale;
}

// Put the mesh's centre at this position and draw it
void ModelObject::Draw(const Camera& rCamera) const
{
    if (m_pModel == nullptr || m_pMaterial == nullptr)
    {
        return;
    }

    glm::mat4 mat4Model = glm::translate(glm::mat4(1.0f), m_v3Position);
    mat4Model = glm::scale(mat4Model, m_v3Scale);
    mat4Model = glm::translate(mat4Model, -m_pModel->GetCentre());

    m_pMaterial->Bind(rCamera, mat4Model);
    m_pModel->Draw();
}
