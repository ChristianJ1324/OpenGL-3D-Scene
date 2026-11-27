#version 460 core

in vec3 vCubemapDirection;
uniform samplerCube uSkybox;
out vec4 FragColour;

// Pick the sky colour for this direction
void main()
{
    FragColour = texture(uSkybox, vCubemapDirection);
}