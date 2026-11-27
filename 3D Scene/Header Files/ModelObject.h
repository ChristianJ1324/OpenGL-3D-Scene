/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : ModelObject.h
Description : Places and draws a model
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#pragma once

#include <glm/glm.hpp>

class Camera;
class Material;
class Model;

// position, scale and material for one object in the scene
class ModelObject
{
public:
    void Initialise(const Model& rModel, const Material& rMaterial);
    void SetPosition(const glm::vec3& rv3Position);
    const glm::vec3& GetPosition() const;
    void Move(const glm::vec3& rv3Displacement);
    void SetScale(const glm::vec3& rv3Scale);
    void Draw(const Camera& rCamera) const;

private:
    const Model* m_pModel = nullptr;
    const Material* m_pMaterial = nullptr;
    glm::vec3 m_v3Position = glm::vec3(0.0f);
    glm::vec3 m_v3Scale = glm::vec3(1.0f);
};
