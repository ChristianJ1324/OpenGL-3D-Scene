#version 460 core

in vec3 vWorldPosition;
in vec3 vWorldNormal;
in vec2 vTexCoords;

uniform vec3 uCameraPosition;
uniform sampler2D uDiffuse;
uniform sampler2D uReflectionMap;
uniform samplerCube uSkybox;
out vec4 FragColour;

// Mix the texture with the reflection using the map
void main()
{
    vec3 incidentDirection = normalize(vWorldPosition - uCameraPosition);
    vec3 reflectionDirection = reflect(incidentDirection, normalize(vWorldNormal));
    vec4 diffuseColour = texture(uDiffuse, vTexCoords);
    vec4 reflectedColour = vec4(texture(uSkybox, reflectionDirection).rgb, 1.0);

    // black leaves the texture alone, grey blends, white is all reflection
    float reflectionAmount = texture(uReflectionMap, vTexCoords).r;
    FragColour = mix(diffuseColour, reflectedColour, reflectionAmount);
}