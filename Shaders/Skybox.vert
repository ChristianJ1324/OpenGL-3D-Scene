#version 460 core

layout (location = 0) in vec3 aPosition;
uniform mat4 uView;
uniform mat4 uProjection;
out vec3 vCubemapDirection;

// Put the skybox behind everything else
void main()
{
    vCubemapDirection = aPosition;
    vec4 projectedPosition = uProjection * uView * vec4(aPosition, 1.0);
    // z/w ends up as 1, so the sky stays behind the models
    gl_Position = projectedPosition.xyww;
}