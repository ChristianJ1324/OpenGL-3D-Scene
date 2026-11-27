/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : Camera.cpp
Description : Camera movement and view calculations
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#include "Camera.h"
#include <cmath>
#include <glm/gtc/matrix_transform.hpp>

// Set the camera up for the current window size
void Camera::Initialise(float fWindowWidth, float fWindowHeight)
{
    m_fWindowWidth = fWindowWidth > 0.0f ? fWindowWidth : DEFAULT_WINDOW_WIDTH;
    m_fWindowHeight = fWindowHeight > 0.0f ? fWindowHeight : DEFAULT_WINDOW_HEIGHT;
    m_bPerspective = true;
    m_bOrbiting = true;
    m_v3Target = glm::vec3(0.0f);

    m_v3Position = INITIAL_POSITION;
    m_v3LookDirection = LOOK_DIRECTION;
    m_v3UpDirection = UP_DIRECTION;

    CalculateProjectionMatrix();
    CalculateViewMatrix();
}

// Move around the target using delta time
void Camera::Update(float fDeltaTime)
{
    if (!m_bPerspective || !m_bOrbiting)
    {
        return;
    }
    const float fAngle = m_fOrbitSpeed * fDeltaTime;
    const glm::vec3 v3Offset = m_v3Position - m_v3Target;
    const float fX = v3Offset.x * std::cos(fAngle) + v3Offset.z * std::sin(fAngle);
    const float fZ = -v3Offset.x * std::sin(fAngle) + v3Offset.z * std::cos(fAngle);
    m_v3Position.x = m_v3Target.x + fX;
    m_v3Position.z = m_v3Target.z + fZ;
    m_v3LookDirection = glm::normalize(m_v3Target - m_v3Position);
    CalculateViewMatrix();
}

// Update the projection when the window changes size so the scene still fits
void Camera::SetWindowSize(float fNewWidth, float fNewHeight)
{
    if (fNewWidth > 0.0f && fNewHeight > 0.0f)
    {
        m_fWindowWidth = fNewWidth;
        m_fWindowHeight = fNewHeight;
        CalculateProjectionMatrix();
    }
}

// keep looking the same way when moving away from the statue
void Camera::CalculateViewMatrix()
{
    m_mat4View = glm::lookAt(m_v3Position, m_v3Position + m_v3LookDirection, m_v3UpDirection);
}

// Set the view size for the 3D scene or the UI
void Camera::CalculateProjectionMatrix()
{
    if (m_bPerspective)
    {
        m_mat4Projection = glm::perspective(glm::radians(m_fFieldOfViewDegrees),
            m_fWindowWidth / m_fWindowHeight, NEAR_PLANE, FAR_PLANE);
        return;
    }
    const float fHalfWidth = m_fWindowWidth * 0.5f;
    const float fHalfHeight = m_fWindowHeight * 0.5f;

    m_mat4Projection = glm::ortho(
        -fHalfWidth,
        fHalfWidth,
        -fHalfHeight,
        fHalfHeight,
        NEAR_PLANE,
        FAR_PLANE);
}

const glm::mat4& Camera::GetViewMatrix() const
{
    return m_mat4View;
}

const glm::mat4& Camera::GetProjectionMatrix() const
{
    return m_mat4Projection;
}

const glm::vec3& Camera::GetPosition() const
{
    return m_v3Position;
}

// Switch to the perspective view for the models
void Camera::SetPerspective(float fFieldOfViewDegrees)
{
    if (fFieldOfViewDegrees > 0.0f && fFieldOfViewDegrees < 180.0f)
    {
        m_fFieldOfViewDegrees = fFieldOfViewDegrees;
    }
    m_bPerspective = true;
    CalculateProjectionMatrix();
    CalculateViewMatrix();
}

// The button needs a flat screen-space view
void Camera::SetOrthographic()
{
    m_bPerspective = false;
    CalculateProjectionMatrix();
    CalculateViewMatrix();
}

// Place the camera and update its view
void Camera::SetPosition(const glm::vec3& rv3Position)
{
    m_v3Position = rv3Position;
    if (m_bPerspective)
    {
        m_v3LookDirection = glm::normalize(m_v3Target - m_v3Position);
    }
    CalculateViewMatrix();
}

// pause or resume the automatic orbit
void Camera::ToggleOrbit()
{
    SetOrbiting(!m_bOrbiting);
}

// direction from the camera to whatever it's looking at
glm::vec3 Camera::GetForward() const
{
    return m_v3LookDirection;
}

// Find right from forward and up
glm::vec3 Camera::GetRight() const
{
    return glm::normalize(glm::cross(GetForward(), m_v3UpDirection));
}
// Move the orbit target without changing the camera's offset from it
void Camera::SetTarget(const glm::vec3& rv3Target)
{
    m_v3Position += rv3Target - m_v3Target;
    m_v3Target = rv3Target;
    m_v3LookDirection = glm::normalize(m_v3Target - m_v3Position);
    CalculateViewMatrix();
}

// turn automatic movement on or off
void Camera::SetOrbiting(bool bOrbiting)
{
    m_bOrbiting = bOrbiting;
    if (m_bOrbiting && m_bPerspective)
    {
        m_v3LookDirection = glm::normalize(m_v3Target - m_v3Position);
        CalculateViewMatrix();
    }
}

// Orbit around the target without moving closer or further away
void Camera::Orbit(float fYawRadians, float fPitchRadians)
{
    if (!m_bPerspective)
    {
        return;
    }

    const glm::vec3 v3Offset = m_v3Position - m_v3Target;
    const float fRadius = glm::length(v3Offset);
    if (fRadius <= 0.0f)
    {
        return;
    }

    const float fYaw = std::atan2(v3Offset.x, v3Offset.z) + fYawRadians;
    // use the current angles so changing modes doesn't reset the angle
    const float fPitch = glm::clamp(
        std::asin(glm::clamp(v3Offset.y / fRadius, -1.0f, 1.0f)) + fPitchRadians,
        -glm::radians(PITCH_LIMIT_DEGREES), glm::radians(PITCH_LIMIT_DEGREES));

    // don't let the camera flip over at the top or bottom
    m_v3Position = m_v3Target + fRadius * glm::vec3(
        std::cos(fPitch) * std::sin(fYaw),
        std::sin(fPitch),
        std::cos(fPitch) * std::cos(fYaw));
    m_v3LookDirection = glm::normalize(m_v3Target - m_v3Position);
    CalculateViewMatrix();
}

// Move the camera without turning it
void Camera::Move(const glm::vec3& rv3Displacement)
{
    m_bOrbiting = false;
    m_v3Position += rv3Displacement;
    CalculateViewMatrix();
}

// mouse input already gives a movement amount, so don't multiply it by delta time
void Camera::Look(float fYawRadians, float fPitchRadians)
{
    const float fYaw = std::atan2(m_v3LookDirection.x, -m_v3LookDirection.z) + fYawRadians;
    const float fPitch = glm::clamp(
        std::asin(glm::clamp(m_v3LookDirection.y, -1.0f, 1.0f)) + fPitchRadians,
        -glm::radians(PITCH_LIMIT_DEGREES), glm::radians(PITCH_LIMIT_DEGREES));
    m_v3LookDirection = glm::vec3(std::sin(fYaw) * std::cos(fPitch),
        std::sin(fPitch), -std::cos(fYaw) * std::cos(fPitch));
    m_bOrbiting = false;
    CalculateViewMatrix();
}

// Change the FOV to zoom, keeping the camera in the same place
void Camera::Zoom(float fScrollOffset)
{
    if (m_bPerspective)
    {
        m_fFieldOfViewDegrees = glm::clamp(m_fFieldOfViewDegrees -
            fScrollOffset * SCROLL_SENSITIVITY, MIN_FIELD_OF_VIEW, MAX_FIELD_OF_VIEW);
        CalculateProjectionMatrix();
    }
}

// let input know when automatic orbit is running
bool Camera::IsOrbiting() const
{
    return m_bOrbiting;
}
