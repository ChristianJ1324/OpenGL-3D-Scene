/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : Camera.h
Description : Manages the camera
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#pragma once
#include <glm/glm.hpp>

// the scene and the UI each have their own camera
class Camera
{
public:
    Camera() = default;
    ~Camera() = default;

    void Initialise(float fWindowWidth, float fWindowHeight);
    void Update(float fDeltaTime);
    void SetWindowSize(float fNewWidth, float fNewHeight);
    const glm::mat4& GetViewMatrix() const;
    const glm::mat4& GetProjectionMatrix() const;
    const glm::vec3& GetPosition() const;

    void SetPerspective(float fFieldOfViewDegrees = 45.0f);
    void SetOrthographic();
    void SetPosition(const glm::vec3& rv3Position);
    void ToggleOrbit();
    glm::vec3 GetForward() const;
    glm::vec3 GetRight() const;
    void SetTarget(const glm::vec3& rv3Target);
    void SetOrbiting(bool bOrbiting);
    void Orbit(float fYawRadians, float fPitchRadians);
    void Move(const glm::vec3& rv3Displacement);
    void Look(float fYawRadians, float fPitchRadians);
    void Zoom(float fScrollOffset);
    bool IsOrbiting() const;

private:
    static constexpr float DEFAULT_WINDOW_WIDTH = 1280.0f;
    static constexpr float DEFAULT_WINDOW_HEIGHT = 720.0f;
    static constexpr float NEAR_PLANE = 0.1f;
    static constexpr float FAR_PLANE = 1000.0f;
    static constexpr float PITCH_LIMIT_DEGREES = 85.0f;
    static constexpr float MIN_FIELD_OF_VIEW = 15.0f;
    static constexpr float MAX_FIELD_OF_VIEW = 75.0f;
    static constexpr float SCROLL_SENSITIVITY = 2.0f;
    inline static const glm::vec3 INITIAL_POSITION = glm::vec3(0.0f, 0.0f, 3.0f);
    inline static const glm::vec3 LOOK_DIRECTION = glm::vec3(0.0f, 0.0f, -1.0f);
    inline static const glm::vec3 UP_DIRECTION = glm::vec3(0.0f, 1.0f, 0.0f);

    void CalculateViewMatrix();
    void CalculateProjectionMatrix();

    // Where the camera is and which way it looks
    glm::vec3 m_v3Position = INITIAL_POSITION;
    glm::vec3 m_v3LookDirection = LOOK_DIRECTION;
    glm::vec3 m_v3UpDirection = UP_DIRECTION;
    glm::vec3 m_v3Target = glm::vec3(0.0f);
    bool m_bPerspective = true;
    float m_fFieldOfViewDegrees = 45.0f;
    bool m_bOrbiting = true;
    float m_fOrbitSpeed = 0.2f;

    // Matrices sent to the textured quads
    glm::mat4 m_mat4View = glm::mat4(1.0f);
    glm::mat4 m_mat4Projection = glm::mat4(1.0f);

    // Window size used to keep the camera view the right size
    float m_fWindowWidth = DEFAULT_WINDOW_WIDTH;
    float m_fWindowHeight = DEFAULT_WINDOW_HEIGHT;

};
