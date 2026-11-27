/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : Application.cpp
Description : Runs the application
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#include "Application.h"
#include "TextureLoader.h"
#include <array>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <random>
#include <string>
#include <vector>
#include <glfw3.h>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/matrix_transform.hpp>

// the assets can be next to the program or one folder up
static std::string GetResourcePath(const char* szRelativePath)
{
    if (std::filesystem::exists(szRelativePath))
    {
        return szRelativePath;
    }

    return std::string("../") + szRelativePath;
}

// Clear the renderer before GLFW removes the OpenGL context
Application::~Application()
{
    Shutdown();
}

// Open the window and load the scene
bool Application::Initialise()
{
    if (glfwInit() == GLFW_FALSE)
    {
        std::cout << "Could not initialise GLFW\n";
        return false;
    }

    // Use the same core profile as the shaders
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, OPENGL_MAJOR_VERSION);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, OPENGL_MINOR_VERSION);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_SAMPLES, MSAA_SAMPLES);

    m_pWindow = glfwCreateWindow(
        WINDOW_WIDTH,
        WINDOW_HEIGHT,
        WINDOW_TITLE,
        nullptr,
        nullptr);

    if (m_pWindow == nullptr)
    {
        std::cout << "Could not create the GLFW window\n";
        return false;
    }

    glfwMakeContextCurrent(m_pWindow);
    glfwSwapInterval(1);

    // Keep this pointer for the resize callback
    glfwSetWindowUserPointer(m_pWindow, this);

    // Initialise OpenGL function pointers
    glewExperimental = GL_TRUE;
    GLenum glewResult = glewInit();

    if (glewResult != GLEW_OK)
    {
        std::cout << "Could not initialise GLEW: "
                  << reinterpret_cast<const char*>(glewGetErrorString(glewResult))
                  << "\n";
        return false;
    }

    m_bOpenGLReady = true;
    glEnable(GL_MULTISAMPLE);
    glfwGetFramebufferSize(m_pWindow, &m_iFramebufferWidth, &m_iFramebufferHeight);
    glViewport(0, 0, m_iFramebufferWidth, m_iFramebufferHeight);
    glfwSetFramebufferSizeCallback(m_pWindow, ResizeWindow);
    glfwSetScrollCallback(m_pWindow, ScrollWindow);
    m_bRawMouseSupported = glfwRawMouseMotionSupported() == GLFW_TRUE;

    // as per the amazing lecturers feedback, only need to call glClearColor once at the start!!! thank you!
    glClearColor(
        BACKGROUND_RED,
        BACKGROUND_GREEN,
        BACKGROUND_BLUE,
        BACKGROUND_ALPHA);

    // need the camera ready before drawing anything
    m_camera.Initialise(
        static_cast<float>(m_iFramebufferWidth),
        static_cast<float>(m_iFramebufferHeight));

    return InitialiseModels() && InitialiseUI();
}

// Main loop, check input and move things before drawing
void Application::Run()
{
    m_dPreviousTime = glfwGetTime();
    while (glfwWindowShouldClose(m_pWindow) == GLFW_FALSE)
    {
        glfwPollEvents();
        m_dCurrentTime = glfwGetTime();
        m_fDeltaTime = static_cast<float>(m_dCurrentTime - m_dPreviousTime);
        m_dPreviousTime = m_dCurrentTime;
        HandleInput();
        if (m_iFramebufferWidth == 0 || m_iFramebufferHeight == 0)
        {
            SetMouseLook(false);
            glfwWaitEvents();
            m_dPreviousTime = glfwGetTime();
            continue;
        }
        HandleMouseInput();
        MoveCamera();
        m_camera.Update(m_fDeltaTime);
        m_lightManager.Update(m_camera);
        Draw();
    }
}

// Resize the view with the window
void Application::ResizeWindow(
    GLFWwindow* pWindow,
    int iWidth,
    int iHeight)
{
    glViewport(0, 0, iWidth, iHeight);

    Application* pApp = static_cast<Application*>(glfwGetWindowUserPointer(pWindow));
    if (pApp != nullptr)
    {
        pApp->m_iFramebufferWidth = iWidth;
        pApp->m_iFramebufferHeight = iHeight;
        pApp->m_camera.SetWindowSize(
            static_cast<float>(iWidth),
            static_cast<float>(iHeight));
        pApp->m_uiCamera.SetWindowSize(
            static_cast<float>(iWidth),
            static_cast<float>(iHeight));
        pApp->UpdateButtonPosition();
    }
}

// scroll changes the scene FOV, the button keeps the same size
void Application::ScrollWindow(GLFWwindow* pWindow, double, double dYOffset)
{
    Application* pApp = static_cast<Application*>(glfwGetWindowUserPointer(pWindow));
    if (pApp != nullptr)
    {
        pApp->m_camera.Zoom(static_cast<float>(dYOffset));
    }
}

// Check the close key and the toggle keys
void Application::HandleInput()
{
    if (glfwGetKey(m_pWindow, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(m_pWindow, GLFW_TRUE);
    }
    if (WasKeyPressed(GLFW_KEY_TAB, m_bTabDown))
    {
        SetMouseLook(false);
        m_camera.ToggleOrbit();
    }
    if (WasKeyPressed(GLFW_KEY_4, m_bViewKeyDown))
    {
        m_bOverview = !m_bOverview;
        SetMouseLook(false);
        SetSceneView();
        std::cout << (m_bOverview ? "Overview: the whole grid\n" : "Plaza view: editor camera\n");
    }
    if (WasKeyPressed(GLFW_KEY_1, m_bPointLightKeyDown))
    {
        m_lightManager.TogglePointLights();
    }
    if (WasKeyPressed(GLFW_KEY_2, m_bDirectionalKeyDown))
    {
        m_lightManager.ToggleDirectionalLight();
    }
    if (WasKeyPressed(GLFW_KEY_3, m_bSpotKeyDown))
    {
        m_lightManager.ToggleSpotLight();
    }
    if (WasKeyPressed(GLFW_KEY_C, m_bCursorKeyDown))
    {
        m_bCursorVisible = !m_bCursorVisible;
        if (!m_bCameraLooking)
        {
            glfwSetInputMode(m_pWindow, GLFW_CURSOR, m_bCursorVisible ? GLFW_CURSOR_NORMAL : GLFW_CURSOR_HIDDEN);
        }
    }
    if (WasKeyPressed(GLFW_KEY_F, m_bWireframeKeyDown))
    {
        m_bWireframe = !m_bWireframe;
        glPolygonMode(GL_FRONT_AND_BACK, m_bWireframe ? GL_LINE : GL_FILL);
    }
    if (WasKeyPressed(GLFW_KEY_P, m_bCoordinatesKeyDown))
    {
        PrintCursorCoordinates();
    }
}

// Models first, then the sky and the button on top
void Application::Draw()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    m_groundObject.Draw(m_camera);
    m_statueObject.Draw(m_camera);
    for (const ModelObject& rProp : m_aProps)
    {
        rProp.Draw(m_camera);
    }
    m_instancedMaterial.Bind(m_camera, glm::mat4(1.0f));
    m_cageModel.DrawInstanced();
    m_gemModel.DrawInstanced();
    DrawLightMarkers();
    m_skybox.Draw(m_camera);
    DrawUI();
    glfwSwapBuffers(m_pWindow);
}

// Release everything before closing the window
void Application::Shutdown()
{
    if (m_pWindow != nullptr)
    {
        glfwMakeContextCurrent(m_pWindow);

        if (m_bOpenGLReady)
        {
            // do this while OpenGL still has a window to work with
            m_statueMaterial.Shutdown();
            m_groundMaterial.Shutdown();
            m_instancedMaterial.Shutdown();
            m_propMaterial.Shutdown();
            m_markerMaterial.Shutdown();
            m_skybox.Shutdown();
            m_statueModel.Shutdown();
            m_groundModel.Shutdown();
            m_cageModel.Shutdown();
            m_gemModel.Shutdown();
            for (Model& rModel : m_aPropModels)
            {
                rModel.Shutdown();
            }
            m_buttonQuad.Shutdown();
            TextureLoader::DeleteTexture(m_uiDiffuseTexture);
            TextureLoader::DeleteTexture(m_uiGroundTexture);
            TextureLoader::DeleteTexture(m_uiAlternateDiffuseTexture);
            TextureLoader::DeleteTexture(m_uiButtonTexture);
            TextureLoader::DeleteTexture(m_uiButtonHoverTexture);
            m_bOpenGLReady = false;
        }

        glfwDestroyWindow(m_pWindow);
        m_pWindow = nullptr;
    }

    glfwTerminate();
}
// Load the statue first, then the floor and the cage field
bool Application::InitialiseModels()
{
    glDisable(GL_BLEND);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);
    glEnable(GL_TEXTURE_CUBE_MAP_SEAMLESS);
    m_lightManager.Initialise();
    SetSceneView();
    if (!m_statueModel.Initialise(GetResourcePath(STATUE_MODEL_PATH).c_str()) ||
        !m_statueMaterial.Initialise(GetResourcePath(MODEL_VERTEX_SHADER).c_str(), GetResourcePath(BLINN_PHONG_FRAGMENT_SHADER).c_str()))
    {
        return false;
    }
    m_uiDiffuseTexture = TextureLoader::LoadTexture(GetResourcePath(DIFFUSE_TEXTURE_PATH).c_str(), false);
    if (m_uiDiffuseTexture == 0)
    {
        return false;
    }
    m_statueMaterial.SetDiffuseTexture(m_uiDiffuseTexture);
    m_statueMaterial.SetLightManager(m_lightManager);
    m_statueMaterial.SetShininess(MODEL_SHININESS);
    m_statueObject.Initialise(m_statueModel, m_statueMaterial);
    m_statueObject.SetScale(glm::vec3(STATUE_HEIGHT / m_statueModel.GetSize().y));
    m_statueObject.SetPosition(m_v3SceneTarget);
    if (!InitialiseGround() || !InitialiseInstances() || !InitialiseGems() ||
        !InitialiseProps() || !InitialiseLightMarkers() || !InitialiseSkybox())
    {
        return false;
    }
    std::cout << "Scene: 10 textured model types, " << m_cageModel.GetInstanceCount()
        << " skeleton cages and " << m_gemModel.GetInstanceCount() << " gem spike instances\n"
        << "1 point lights, 2 directional light, 3 camera spotlight\n"
        << "W/S forward/back, A/D strafe, Q/E up/down, Shift faster\n"
        << "Hold right mouse to look, scroll to zoom\n"
        << "4 switches overview/plaza, Tab toggles automatic orbit\n"
        << "C cursor, F wireframe, P cursor coordinates, Escape close\n"
        << "Click the bottom-left button to switch the statue texture\n";
    return true;
}

// Repeat the floor image every four units so the tiles stay a sensible size
bool Application::InitialiseGround()
{
    if (!m_groundModel.InitialisePlane(GROUND_WIDTH, GROUND_DEPTH, FLOOR_TILE_SIZE) ||
        !m_groundMaterial.Initialise(GetResourcePath(MODEL_VERTEX_SHADER).c_str(), GetResourcePath(BLINN_PHONG_FRAGMENT_SHADER).c_str()))
    {
        return false;
    }
    m_uiGroundTexture = TextureLoader::LoadTexture(GetResourcePath(FLOOR_TEXTURE_PATH).c_str(), true);
    if (m_uiGroundTexture == 0)
    {
        return false;
    }
    m_groundMaterial.SetDiffuseTexture(m_uiGroundTexture);
    m_groundMaterial.SetLightManager(m_lightManager);
    m_groundMaterial.SetShininess(GROUND_SHININESS);
    m_groundObject.Initialise(m_groundModel, m_groundMaterial);
    m_groundObject.SetPosition(m_v3GroundPosition);
    return true;
}

// Work out the cage positions once and send the matrices to the instance buffer
bool Application::InitialiseInstances()
{
    if (!m_cageModel.Initialise(GetResourcePath(CAGE_MODEL_PATH).c_str()) ||
        !m_instancedMaterial.Initialise(GetResourcePath(INSTANCED_VERTEX_SHADER).c_str(), GetResourcePath(BLINN_PHONG_FRAGMENT_SHADER).c_str()))
    {
        return false;
    }
    m_instancedMaterial.SetDiffuseTexture(m_uiDiffuseTexture);
    m_instancedMaterial.SetLightManager(m_lightManager);
    m_instancedMaterial.SetShininess(MODEL_SHININESS);

    std::mt19937 random(INSTANCE_SEED);
    std::uniform_real_distribution<float> rotation(0.0f, glm::two_pi<float>());
    std::uniform_real_distribution<float> scale(MIN_INSTANCE_SCALE, MAX_INSTANCE_SCALE);
    std::vector<glm::mat4> aMatrices;
    aMatrices.reserve(INSTANCE_COUNT);
    const float fBaseScale = STATUE_HEIGHT * CAGE_HEIGHT_RATIO / m_cageModel.GetSize().y;
    for (int iRow = 0; iRow < INSTANCE_ROW_COUNT; ++iRow)
    {
        for (int iColumn = 0; iColumn < INSTANCE_COLUMN_COUNT; ++iColumn)
        {
            // reserve the centre cells for the statue, keeping the rest on the same grid
            if (iRow >= (INSTANCE_ROW_COUNT - CLEARING_ROW_COUNT) / 2 &&
                iRow < (INSTANCE_ROW_COUNT + CLEARING_ROW_COUNT) / 2 &&
                iColumn >= (INSTANCE_COLUMN_COUNT - CLEARING_COLUMN_COUNT) / 2 &&
                iColumn < (INSTANCE_COLUMN_COUNT + CLEARING_COLUMN_COUNT) / 2)
            {
                continue;
            }
            const float fScale = fBaseScale * scale(random);
            // subtract half the grid span so the rows and columns sit evenly around zero
            const glm::vec3 v3Position(
                (static_cast<float>(iColumn) - (INSTANCE_COLUMN_COUNT - 1) * 0.5f) * GRID_SPACING,
                m_cageModel.GetSize().y * fScale * 0.5f,
                (static_cast<float>(iRow) - (INSTANCE_ROW_COUNT - 1) * 0.5f) * GRID_SPACING);

            // centre before scaling, then raise it by half its height so its feet stay on the floor
            glm::mat4 mat4Model = glm::translate(glm::mat4(1.0f), v3Position);
            mat4Model = glm::rotate(mat4Model, rotation(random), glm::vec3(0.0f, 1.0f, 0.0f));
            mat4Model = glm::scale(mat4Model, glm::vec3(fScale));
            mat4Model = glm::translate(mat4Model, -m_cageModel.GetCentre());
            aMatrices.push_back(mat4Model);
        }
    }
    return m_cageModel.InitialiseInstances(aMatrices);
}

// Scatter smaller spikes inside the clearing, leaving space immediately around the statue
bool Application::InitialiseGems()
{
    if (!m_gemModel.Initialise(GetResourcePath(GEM_MODEL_PATH).c_str()))
    {
        return false;
    }
    std::mt19937 random(GEM_SEED);
    std::uniform_real_distribution<float> radiusOffset(-GEM_RADIUS_JITTER, GEM_RADIUS_JITTER);
    std::uniform_real_distribution<float> angleOffset(-glm::radians(GEM_ANGLE_JITTER), glm::radians(GEM_ANGLE_JITTER));
    std::uniform_real_distribution<float> rotation(0.0f, glm::two_pi<float>());
    std::uniform_real_distribution<float> scale(GEM_MIN_SCALE, GEM_MAX_SCALE);
    std::vector<glm::mat4> aMatrices;
    aMatrices.reserve(GEM_COUNT);
    const float fBaseScale = GEM_HEIGHT / m_gemModel.GetSize().y;
    // split the space into five rings, with 20 gems taking equal steps around each one
    const float fRingWidth = (GEM_OUTER_RADIUS - GEM_INNER_RADIUS) / GEM_RING_COUNT;
    const float fAngleStep = glm::two_pi<float>() / GEMS_PER_RING;
    for (int iRing = 0; iRing < GEM_RING_COUNT; ++iRing)
    {
        for (int iGem = 0; iGem < GEMS_PER_RING; ++iGem)
        {
            // use the middle of each ring, then stagger alternate rings by half an angle step
            const float fRadius = GEM_INNER_RADIUS + (static_cast<float>(iRing) + 0.5f) * fRingWidth + radiusOffset(random);
            const float fAngle = (static_cast<float>(iGem) + static_cast<float>(iRing % 2) * 0.5f) * fAngleStep + angleOffset(random);
            const float fScale = fBaseScale * scale(random);
            // sin and cos turn the angle and radius into X/Z, half the height keeps it on the floor
            const glm::vec3 v3Position(std::sin(fAngle) * fRadius,
                m_gemModel.GetSize().y * fScale * 0.5f, std::cos(fAngle) * fRadius);
            glm::mat4 mat4Model = glm::translate(glm::mat4(1.0f), v3Position);
            mat4Model = glm::rotate(mat4Model, rotation(random), glm::vec3(0.0f, 1.0f, 0.0f));
            mat4Model = glm::scale(mat4Model, glm::vec3(fScale));
            mat4Model = glm::translate(mat4Model, -m_gemModel.GetCentre());
            aMatrices.push_back(mat4Model);
        }
    }
    return m_gemModel.InitialiseInstances(aMatrices);
}

// The seven extra models share the atlas and lighting material
bool Application::InitialiseProps()
{
    if (!m_propMaterial.Initialise(GetResourcePath(MODEL_VERTEX_SHADER).c_str(), GetResourcePath(BLINN_PHONG_FRAGMENT_SHADER).c_str()))
    {
        return false;
    }
    m_propMaterial.SetDiffuseTexture(m_uiDiffuseTexture);
    m_propMaterial.SetLightManager(m_lightManager);
    m_propMaterial.SetShininess(MODEL_SHININESS);
    for (int iProp = 0; iProp < PROP_COUNT; ++iProp)
    {
        if (!m_aPropModels[iProp].Initialise(GetResourcePath(m_aPropSetup[iProp].szModelPath).c_str()))
        {
            return false;
        }
        const glm::vec3& rv3Size = m_aPropModels[iProp].GetSize();
        // Use the longest side so the wide, flat rock doesn't become enormous
        const float fScale = m_aPropSetup[iProp].fSize / glm::max(rv3Size.x, glm::max(rv3Size.y, rv3Size.z));
        m_aProps[iProp].Initialise(m_aPropModels[iProp], m_propMaterial);
        m_aProps[iProp].SetScale(glm::vec3(fScale));
        m_aProps[iProp].SetPosition(m_aPropSetup[iProp].v3Position + glm::vec3(0.0f, rv3Size.y * fScale * 0.5f, 0.0f));
    }
    return true;
}

// Reuse the spike mesh for the two unlit light markers
bool Application::InitialiseLightMarkers()
{
    if (!m_markerMaterial.Initialise(GetResourcePath(MODEL_VERTEX_SHADER).c_str(), GetResourcePath(MARKER_FRAGMENT_SHADER).c_str()))
    {
        return false;
    }
    for (int iLight = 0; iLight < LightManager::POINT_LIGHT_COUNT; ++iLight)
    {
        m_aLightMarkers[iLight].Initialise(m_gemModel, m_markerMaterial);
        m_aLightMarkers[iLight].SetScale(glm::vec3(LIGHT_MARKER_HEIGHT / m_gemModel.GetSize().y));
        m_aLightMarkers[iLight].SetPosition(m_lightManager.GetPointLight(iLight).v3Position);
    }
    return true;
}

// Draw the markers in their light colours, leave them hidden when the lights are off
void Application::DrawLightMarkers()
{
    if (!m_lightManager.ArePointLightsEnabled())
    {
        return;
    }
    for (int iLight = 0; iLight < LightManager::POINT_LIGHT_COUNT; ++iLight)
    {
        m_markerMaterial.SetColour(m_lightManager.GetPointLight(iLight).v3Colour);
        m_aLightMarkers[iLight].Draw(m_camera);
    }
}

// Switch between seeing the whole grid and looking around the statue
void Application::SetSceneView()
{
    m_camera.SetTarget(m_v3SceneTarget);
    m_camera.SetPosition(m_bOverview ? m_v3OverviewPosition : m_v3ClosePosition);
    m_camera.SetPerspective(SCENE_FIELD_OF_VIEW);
    m_camera.SetOrbiting(false);
}

// Load the six sky images, Front is -Z and Back is +Z in this set
bool Application::InitialiseSkybox()
{
    const std::array<std::string, 6> aFacePaths =
    {
        GetResourcePath(SKYBOX_FACE_PATHS[0]),
        GetResourcePath(SKYBOX_FACE_PATHS[1]),
        GetResourcePath(SKYBOX_FACE_PATHS[2]),
        GetResourcePath(SKYBOX_FACE_PATHS[3]),
        GetResourcePath(SKYBOX_FACE_PATHS[4]),
        GetResourcePath(SKYBOX_FACE_PATHS[5])
    };
    std::array<const char*, 6> aFaces;
    for (size_t uiFace = 0; uiFace < aFaces.size(); ++uiFace)
    {
        aFaces[uiFace] = aFacePaths[uiFace].c_str();
    }
    return m_skybox.Initialise(aFaces,
        GetResourcePath(SKYBOX_VERTEX_SHADER).c_str(), GetResourcePath(SKYBOX_FRAGMENT_SHADER).c_str());
}

// Print the mouse position inside the window and on the screen
void Application::PrintCursorCoordinates()
{
    glfwGetCursorPos(m_pWindow, &m_dCursorX, &m_dCursorY);
    glfwGetWindowPos(m_pWindow, &m_iWindowX, &m_iWindowY);
    std::cout << "Cursor window: (" << m_dCursorX << ", " << m_dCursorY
        << "), screen: (" << m_iWindowX + m_dCursorX << ", " << m_iWindowY + m_dCursorY << ")\n";
}

// only count the first press, holding a key shouldn't keep toggling it
bool Application::WasKeyPressed(int iKey, bool& rbWasDown)
{
    const bool bDown = glfwGetKey(m_pWindow, iKey) == GLFW_PRESS;
    const bool bPressed = bDown && !rbWasDown;
    rbWasDown = bDown;
    return bPressed;
}

// Set up the button and load both of its images
bool Application::InitialiseUI()
{
    // need blending for the transparent corners of the button
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    m_uiCamera.Initialise(static_cast<float>(m_iFramebufferWidth),
        static_cast<float>(m_iFramebufferHeight));
    m_uiCamera.SetOrthographic();
    UpdateButtonPosition();

    if (!m_buttonQuad.Initialise(
        GetResourcePath(UI_VERTEX_SHADER).c_str(), GetResourcePath(UI_FRAGMENT_SHADER).c_str()))
    {
        return false;
    }
    m_uiButtonTexture = TextureLoader::LoadTexture(GetResourcePath(BUTTON_TEXTURE_PATH).c_str(), false);
    m_uiButtonHoverTexture = TextureLoader::LoadTexture(GetResourcePath(BUTTON_HOVER_TEXTURE_PATH).c_str(), false);
    m_uiAlternateDiffuseTexture = TextureLoader::LoadTexture(GetResourcePath(ALTERNATE_TEXTURE_PATH).c_str(), false);
    return m_uiButtonTexture != 0 && m_uiButtonHoverTexture != 0 && m_uiAlternateDiffuseTexture != 0;
}

// Draw the button at the bottom left, keeping it square
void Application::DrawUI()
{
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    m_buttonQuad.Draw(m_uiCamera.GetProjectionMatrix(), m_uiCamera.GetViewMatrix(),
        m_v3ButtonPosition, glm::vec3(m_v2ButtonSize, 1.0f), 0.0f,
        m_bButtonHovered ? m_uiButtonHoverTexture : m_uiButtonTexture);
    glDisable(GL_BLEND);
    // turn these back on for the models next frame
    glEnable(GL_CULL_FACE);
    glEnable(GL_DEPTH_TEST);
}

// keep the button at the bottom left after a resize
void Application::UpdateButtonPosition()
{
    m_v3ButtonPosition = glm::vec3(-m_iFramebufferWidth * 0.5f + m_fButtonMargin + m_v2ButtonSize.x * 0.5f,
        -m_iFramebufferHeight * 0.5f + m_fButtonMargin + m_v2ButtonSize.y * 0.5f, 0.0f);
}

// Movement follows the camera, except Q/E which always use world Y
void Application::MoveCamera()
{
    m_v3Movement = glm::vec3(0.0f);
    if (m_camera.IsOrbiting())
    {
        return;
    }
    if (glfwGetKey(m_pWindow, GLFW_KEY_W) == GLFW_PRESS)
    {
        m_v3Movement += m_camera.GetForward();
    }
    if (glfwGetKey(m_pWindow, GLFW_KEY_S) == GLFW_PRESS)
    {
        m_v3Movement -= m_camera.GetForward();
    }
    if (glfwGetKey(m_pWindow, GLFW_KEY_D) == GLFW_PRESS)
    {
        m_v3Movement += m_camera.GetRight();
    }
    if (glfwGetKey(m_pWindow, GLFW_KEY_A) == GLFW_PRESS)
    {
        m_v3Movement -= m_camera.GetRight();
    }
    if (glfwGetKey(m_pWindow, GLFW_KEY_Q) == GLFW_PRESS)
    {
        m_v3Movement.y += 1.0f;
    }
    if (glfwGetKey(m_pWindow, GLFW_KEY_E) == GLFW_PRESS)
    {
        m_v3Movement.y -= 1.0f;
    }
    if (glm::dot(m_v3Movement, m_v3Movement) > 0.0f)
    {
        const float fSpeed = CAMERA_MOVE_SPEED *
            (glfwGetKey(m_pWindow, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS ? CAMERA_FAST_MULTIPLIER : 1.0f);
        m_camera.Move(glm::normalize(m_v3Movement) * fSpeed * m_fDeltaTime);
    }
}

// Capture the mouse for looking around, then give it back when finished
void Application::SetMouseLook(bool bLooking)
{
    if (m_bCameraLooking == bLooking)
    {
        return;
    }
    m_bCameraLooking = bLooking;
    if (bLooking)
    {
        glfwSetInputMode(m_pWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        if (m_bRawMouseSupported)
        {
            glfwSetInputMode(m_pWindow, GLFW_RAW_MOUSE_MOTION, GLFW_TRUE);
        }
    }
    else
    {
        if (m_bRawMouseSupported)
        {
            glfwSetInputMode(m_pWindow, GLFW_RAW_MOUSE_MOTION, GLFW_FALSE);
        }
        glfwSetInputMode(m_pWindow, GLFW_CURSOR, m_bCursorVisible ? GLFW_CURSOR_NORMAL : GLFW_CURSOR_HIDDEN);
    }
}

// left click is for the button, hold right mouse to look around
void Application::HandleMouseInput()
{
    glfwGetWindowSize(m_pWindow, &m_iWindowWidth, &m_iWindowHeight);
    m_bWindowHovered = glfwGetWindowAttrib(m_pWindow, GLFW_HOVERED) == GLFW_TRUE;
    m_bWindowFocused = glfwGetWindowAttrib(m_pWindow, GLFW_FOCUSED) == GLFW_TRUE;
    const bool bWasLooking = m_bCameraLooking;
    SetMouseLook(m_bWindowFocused && !m_camera.IsOrbiting() &&
        glfwGetMouseButton(m_pWindow, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS);
    glfwGetCursorPos(m_pWindow, &m_dCursorX, &m_dCursorY);
    m_bButtonHovered = false;
    if (m_iWindowWidth > 0 && m_iWindowHeight > 0 && m_bWindowHovered && !m_bCameraLooking)
    {
        m_fCursorFramebufferX = static_cast<float>(m_dCursorX) * m_iFramebufferWidth / m_iWindowWidth;
        // mouse Y starts at the top, the button's Y starts at the bottom
        m_fCursorFramebufferY = m_iFramebufferHeight -
            static_cast<float>(m_dCursorY) * m_iFramebufferHeight / m_iWindowHeight;
        m_bButtonHovered = m_fCursorFramebufferX >= m_fButtonMargin && m_fCursorFramebufferX <= m_fButtonMargin + m_v2ButtonSize.x &&
            m_fCursorFramebufferY >= m_fButtonMargin && m_fCursorFramebufferY <= m_fButtonMargin + m_v2ButtonSize.y;
    }
    m_bPreviousMouseDown = m_bMouseDown;
    m_bMouseDown = glfwGetMouseButton(m_pWindow, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS;
    m_bMousePressed = m_bMouseDown && !m_bPreviousMouseDown;
    if (m_bMousePressed && m_bWindowFocused && m_bButtonHovered)
    {
        m_bAlternateTexture = !m_bAlternateTexture;
        m_statueMaterial.SetDiffuseTexture(m_bAlternateTexture ? m_uiAlternateDiffuseTexture : m_uiDiffuseTexture);
    }
    if (m_bCameraLooking && bWasLooking)
    {
        // Skip the first captured position so entering mouse look doesn't jump
        m_camera.Look(static_cast<float>(m_dCursorX - m_dPreviousCursorX) * m_fMouseLookSensitivity,
            static_cast<float>(m_dPreviousCursorY - m_dCursorY) * m_fMouseLookSensitivity);
    }
    m_dPreviousCursorX = m_dCursorX;
    m_dPreviousCursorY = m_dCursorY;
}
