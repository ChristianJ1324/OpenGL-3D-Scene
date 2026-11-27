/***********************************************************************
Bachelor of Software Engineering
Media Design School
Auckland
New Zealand
(c) [2026] Media Design School
File Name : Application.h
Description : Manages and coordinates the application
Author : Christian Jamieson
Mail : christian.jamieson@mds.ac.nz
**************************************************************************/

#pragma once

#include <array>
#include <glew.h>

#include "Camera.h"
#include "LightManager.h"
#include "Material.h"
#include "Model.h"
#include "ModelObject.h"
#include "Skybox.h"
#include "TexturedQuad.h"

struct GLFWwindow;

// the window, scene and controls live here
class Application
{
public:
    Application() = default;
    ~Application();

    bool Initialise();
    void Run();

private:
    // Window size and OpenGL version
    static constexpr int WINDOW_WIDTH = 1280;
    static constexpr int WINDOW_HEIGHT = 720;
    static constexpr int OPENGL_MAJOR_VERSION = 4;
    static constexpr int OPENGL_MINOR_VERSION = 6;
    static constexpr char WINDOW_TITLE[] = "GD1P04 - 3D Scene";

    // Clear colour used behind all the textures
    static constexpr float BACKGROUND_RED = 0.12f;
    static constexpr float BACKGROUND_GREEN = 0.14f;
    static constexpr float BACKGROUND_BLUE = 0.18f;
    static constexpr float BACKGROUND_ALPHA = 1.0f;

    static constexpr int MSAA_SAMPLES = 4;

    // leave a gap in the middle for the statue and lights
    static constexpr float STATUE_HEIGHT = 4.5f;
    static constexpr float CAGE_HEIGHT_RATIO = 3.0f;
    static constexpr int INSTANCE_ROW_COUNT = 32;
    static constexpr int INSTANCE_COLUMN_COUNT = 32;
    static constexpr int CLEARING_ROW_COUNT = 4;
    static constexpr int CLEARING_COLUMN_COUNT = 6;
    static constexpr int INSTANCE_COUNT = INSTANCE_ROW_COUNT * INSTANCE_COLUMN_COUNT -
        CLEARING_ROW_COUNT * CLEARING_COLUMN_COUNT;
    static_assert(INSTANCE_COUNT == 1000);
    static constexpr unsigned int INSTANCE_SEED = 104;
    static constexpr float GRID_SPACING = 9.5f;
    // enough size difference to see from the overview, without crowding the next grid cell
    static constexpr float MIN_INSTANCE_SCALE = 0.65f;
    static constexpr float MAX_INSTANCE_SCALE = 1.25f;
    static constexpr float GROUND_WIDTH = 330.0f;
    static constexpr float GROUND_DEPTH = 330.0f;
    static constexpr float FLOOR_TILE_SIZE = 4.0f;
    static constexpr float SCENE_FIELD_OF_VIEW = 65.0f;
    static constexpr float MODEL_SHININESS = 32.0f;
    static constexpr float GROUND_SHININESS = 16.0f;
    static constexpr int GEM_RING_COUNT = 5;
    static constexpr int GEMS_PER_RING = 20;
    static constexpr int GEM_COUNT = GEM_RING_COUNT * GEMS_PER_RING;
    static constexpr unsigned int GEM_SEED = 105;
    static constexpr float GEM_HEIGHT = 1.5f;
    static constexpr float GEM_INNER_RADIUS = 5.5f;
    static constexpr float GEM_OUTER_RADIUS = 16.5f;
    static constexpr float GEM_RADIUS_JITTER = 0.3f;
    static constexpr float GEM_ANGLE_JITTER = 2.0f;
    static constexpr float GEM_MIN_SCALE = 0.8f;
    static constexpr float GEM_MAX_SCALE = 1.2f;
    static constexpr float LIGHT_MARKER_HEIGHT = 1.0f;
    static constexpr int PROP_COUNT = 7;
    static constexpr float CAMERA_MOVE_SPEED = 20.0f;
    static constexpr float CAMERA_FAST_MULTIPLIER = 4.0f;

    // files used by the scene
    static constexpr char STATUE_MODEL_PATH[] = "Assets/Models_Synty_DungeonPack/SM_Env_Statue_01.obj";
    static constexpr char CAGE_MODEL_PATH[] = "Assets/Models_Synty_DungeonPack/SM_Prop_Skeleton_Cage_01.obj";
    static constexpr char GEM_MODEL_PATH[] = "Assets/Models_Synty_DungeonPack/SM_Env_Gem_Spike_01.obj";
    static constexpr char DIFFUSE_TEXTURE_PATH[] = "Assets/Textures_Synty_DungeonPack/Dungeons_Texture_01.png";
    static constexpr char ALTERNATE_TEXTURE_PATH[] = "Assets/Textures_Synty_DungeonPack/Dungeons_Texture_02.png";
    static constexpr char FLOOR_TEXTURE_PATH[] = "Assets/Textures_Synty_DungeonPack/Dungeons_Texture_FloorTile_09_01.png";
    static constexpr char MODEL_VERTEX_SHADER[] = "Shaders/Model.vert";
    static constexpr char INSTANCED_VERTEX_SHADER[] = "Shaders/ModelInstanced.vert";
    static constexpr char BLINN_PHONG_FRAGMENT_SHADER[] = "Shaders/BlinnPhong.frag";
    static constexpr char MARKER_FRAGMENT_SHADER[] = "Shaders/LightMarker.frag";
    static constexpr char SKYBOX_VERTEX_SHADER[] = "Shaders/Skybox.vert";
    static constexpr char SKYBOX_FRAGMENT_SHADER[] = "Shaders/Skybox.frag";
    static constexpr char UI_VERTEX_SHADER[] = "Shaders/TexturedQuad.vert";
    static constexpr char UI_FRAGMENT_SHADER[] = "Shaders/TexturedQuad.frag";
    static constexpr char BUTTON_TEXTURE_PATH[] = "Assets/BUTTON_1.png";
    static constexpr char BUTTON_HOVER_TEXTURE_PATH[] = "Assets/BUTTON_2.png";
    static constexpr std::array<const char*, 6> SKYBOX_FACE_PATHS =
    {
        "Assets/Corona/Right.png",
        "Assets/Corona/Left.png",
        "Assets/Corona/Top.png",
        "Assets/Corona/Bottom.png",
        "Assets/Corona/Back.png",
        "Assets/Corona/Front.png"
    };

    // Window controls and drawing functions
    static void ResizeWindow(
        GLFWwindow* pWindow,
        int iWidth,
        int iHeight);
    static void ScrollWindow(GLFWwindow* pWindow, double dXOffset, double dYOffset);

    void HandleInput();
    void Draw();
    void Shutdown();

    // scene setup and the button
    bool InitialiseModels();
    bool InitialiseSkybox();
    bool InitialiseGround();
    bool InitialiseInstances();
    bool InitialiseGems();
    bool InitialiseProps();
    bool InitialiseLightMarkers();
    void DrawLightMarkers();
    void SetSceneView();
    void MoveCamera();
    void SetMouseLook(bool bLooking);
    void PrintCursorCoordinates();
    bool WasKeyPressed(int iKey, bool& rbWasDown);
    bool InitialiseUI();
    void DrawUI();
    void UpdateButtonPosition();
    void HandleMouseInput();

    GLFWwindow* m_pWindow = nullptr;
    bool m_bOpenGLReady = false;
    int m_iFramebufferWidth = WINDOW_WIDTH;
    int m_iFramebufferHeight = WINDOW_HEIGHT;
    int m_iWindowWidth = WINDOW_WIDTH;
    int m_iWindowHeight = WINDOW_HEIGHT;
    int m_iWindowX = 0;
    int m_iWindowY = 0;
    double m_dCurrentTime = 0.0;
    double m_dPreviousTime = 0.0;
    float m_fDeltaTime = 0.0f;
    bool m_bTabDown = false;
    bool m_bViewKeyDown = false;
    bool m_bCursorKeyDown = false;
    bool m_bWireframeKeyDown = false;
    bool m_bCoordinatesKeyDown = false;
    bool m_bPointLightKeyDown = false;
    bool m_bDirectionalKeyDown = false;
    bool m_bSpotKeyDown = false;
    bool m_bCursorVisible = true;
    bool m_bWireframe = false;
    bool m_bOverview = true;
    bool m_bRawMouseSupported = false;

    const glm::vec3 m_v3SceneTarget = glm::vec3(0.0f, STATUE_HEIGHT * 0.5f, 0.0f);
    const glm::vec3 m_v3OverviewPosition = glm::vec3(0.0f, 270.0f, 165.0f);
    const glm::vec3 m_v3ClosePosition = glm::vec3(0.0f, 8.0f, 16.0f);
    const glm::vec3 m_v3GroundPosition = glm::vec3(0.0f);
    glm::vec3 m_v3Movement = glm::vec3(0.0f);
    Camera m_camera;

    struct PropSetup
    {
        const char* szModelPath;
        glm::vec3 v3Position;
        float fSize;
    };
    const std::array<PropSetup, PROP_COUNT> m_aPropSetup =
    {{
        { "Assets/Models_Synty_DungeonPack/SM_Env_Bone_Horn_01.obj", glm::vec3(-22.0f, 0.0f, -11.0f), 4.0f },
        { "Assets/Models_Synty_DungeonPack/SM_Env_Bone_Skull_02.obj", glm::vec3(22.0f, 0.0f, -11.0f), 4.0f },
        { "Assets/Models_Synty_DungeonPack/SM_Env_CrackedRock_01.obj", glm::vec3(-22.0f, 0.0f, 0.0f), 5.0f },
        { "Assets/Models_Synty_DungeonPack/SM_Env_Gem_Large_01.obj", glm::vec3(-22.0f, 0.0f, 11.0f), 2.5f },
        { "Assets/Models_Synty_DungeonPack/SM_Env_Gem_Large_02.obj", glm::vec3(22.0f, 0.0f, 11.0f), 2.5f },
        { "Assets/Models_Synty_DungeonPack/SM_Env_Statue_04.obj", glm::vec3(22.0f, 0.0f, 0.0f), 4.0f },
        { "Assets/Models_Synty_DungeonPack/SM_Wep_Banner_05.obj", glm::vec3(0.0f, 0.0f, -18.0f), 3.0f }
    }};
    Model m_statueModel;
    Model m_groundModel;
    Model m_cageModel;
    Model m_gemModel;
    std::array<Model, PROP_COUNT> m_aPropModels;
    Skybox m_skybox;
    LightManager m_lightManager;
    Material m_statueMaterial;
    Material m_groundMaterial;
    Material m_instancedMaterial;
    Material m_propMaterial;
    Material m_markerMaterial;
    ModelObject m_statueObject;
    ModelObject m_groundObject;
    std::array<ModelObject, PROP_COUNT> m_aProps;
    std::array<ModelObject, LightManager::POINT_LIGHT_COUNT> m_aLightMarkers;
    // load these once, no need to read the images again when clicking
    GLuint m_uiDiffuseTexture = 0;
    GLuint m_uiGroundTexture = 0;
    GLuint m_uiAlternateDiffuseTexture = 0;
    GLuint m_uiButtonTexture = 0;
    GLuint m_uiButtonHoverTexture = 0;
    TexturedQuad m_buttonQuad;
    Camera m_uiCamera;
    bool m_bButtonHovered = false;
    bool m_bMouseDown = false;
    bool m_bPreviousMouseDown = false;
    bool m_bMousePressed = false;
    bool m_bWindowHovered = false;
    bool m_bWindowFocused = false;
    bool m_bCameraLooking = false;
    double m_dCursorX = 0.0;
    double m_dCursorY = 0.0;
    float m_fCursorFramebufferX = 0.0f;
    float m_fCursorFramebufferY = 0.0f;
    double m_dPreviousCursorX = 0.0;
    double m_dPreviousCursorY = 0.0;
    const float m_fMouseLookSensitivity = 0.0025f;
    bool m_bAlternateTexture = false;
    glm::vec3 m_v3ButtonPosition = glm::vec3(0.0f);
    const glm::vec2 m_v2ButtonSize = glm::vec2(128.0f, 128.0f);
    const float m_fButtonMargin = 24.0f;

};
