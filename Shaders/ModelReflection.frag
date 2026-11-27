#version 460 core

in vec3 vWorldPosition;
in vec3 vWorldNormal;

uniform vec3 uCameraPosition;
uniform samplerCube uSkybox;
out vec4 FragColour;

// Work out which part of the sky this surface should reflect
void main()
{
    vec3 incidentDirection = normalize(vWorldPosition - uCameraPosition);
    vec3 reflectionDirection = reflect(incidentDirection, normalize(vWorldNormal));
    FragColour = vec4(texture(uSkybox, reflectionDirection).rgb, 1.0);
}