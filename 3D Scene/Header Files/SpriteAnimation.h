/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : SpriteAnimation.h
Description : Manages 2D sprite sheet frames and UV scale and offset calculations
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#pragma once

#include <glm/glm.hpp>

// want to keep sprite sheet timing out of the application class
class SpriteAnimation
{
public:
    SpriteAnimation() = default;
    ~SpriteAnimation() = default;

    void Initialise(
        int iColumnCount,
        int iRowCount,
        int iTotalFrames,
        float fFrameDuration,
        int iTextureWidth,
        int iTextureHeight);

    void Update(float fElapsedTime);

    glm::vec2 GetUVScale() const;
    glm::vec2 GetUVOffset() const;
    int GetCurrentFrame() const;

private:
    int m_iColumnCount = 1;
    int m_iRowCount = 1;
    int m_iTotalFrames = 1;
    int m_iCurrentFrame = 0;
    float m_fFrameDuration = 0.1f;
    int m_iTextureWidth = 1;
    int m_iTextureHeight = 1;
};