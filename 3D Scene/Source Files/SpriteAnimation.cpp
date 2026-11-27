/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : SpriteAnimation.cpp
Description : Frame calculations and texture coordinates for 2D sprite sheet animation
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#include "SpriteAnimation.h"

// Set up the sheet grid and how quickly the frames change
void SpriteAnimation::Initialise(
    int iColumnCount,
    int iRowCount,
    int iTotalFrames,
    float fFrameDuration,
    int iTextureWidth,
    int iTextureHeight)
{
    m_iColumnCount = (iColumnCount > 0) ? iColumnCount : 1;
    m_iRowCount = (iRowCount > 0) ? iRowCount : 1;
    m_iTotalFrames = (iTotalFrames > 0) ? iTotalFrames : 1;
    m_fFrameDuration = (fFrameDuration > 0.0f) ? fFrameDuration : 0.1f;
    m_iTextureWidth = (iTextureWidth > 0) ? iTextureWidth : 1;
    m_iTextureHeight = (iTextureHeight > 0) ? iTextureHeight : 1;
    m_iCurrentFrame = 0;
}

// Work out which frame should be showing from the elapsed time
void SpriteAnimation::Update(float fElapsedTime)
{
    if (m_fFrameDuration <= 0.0f || m_iTotalFrames <= 0)
    {
        return;
    }

    int iTotalSteps = static_cast<int>(fElapsedTime / m_fFrameDuration);
    m_iCurrentFrame = iTotalSteps % m_iTotalFrames;
}

// Work out how much of the sheet one frame takes up
glm::vec2 SpriteAnimation::GetUVScale() const
{
    // Pull the edges in a tiny bit so the next frame does not bleed through
    return glm::vec2(
        (1.0f / static_cast<float>(m_iColumnCount)) - (1.0f / static_cast<float>(m_iTextureWidth)),
        (1.0f / static_cast<float>(m_iRowCount)) - (1.0f / static_cast<float>(m_iTextureHeight)));
}

// Turn the frame number into the column and row it belongs to
glm::vec2 SpriteAnimation::GetUVOffset() const
{
    int iCol = m_iCurrentFrame % m_iColumnCount;
    int iRow = m_iCurrentFrame / m_iColumnCount;

    // stb flips the image so the rows need reading back the other way
    float fUOffset = (static_cast<float>(iCol) / static_cast<float>(m_iColumnCount))
        + (0.5f / static_cast<float>(m_iTextureWidth));
    float fVOffset = (static_cast<float>(m_iRowCount - 1 - iRow) / static_cast<float>(m_iRowCount))
        + (0.5f / static_cast<float>(m_iTextureHeight));

    return glm::vec2(fUOffset, fVOffset);
}

int SpriteAnimation::GetCurrentFrame() const
{
    return m_iCurrentFrame;
}