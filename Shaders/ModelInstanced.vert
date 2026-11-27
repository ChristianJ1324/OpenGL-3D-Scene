#version 460 core

layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec2 aTexCoords;
layout (location = 2) in vec3 aNormal;
layout (location = 3) in mat4 aInstanceModel;

uniform mat4 uView;
uniform mat4 uProjection;

out vec3 vWorldPosition;
out vec3 vWorldNormal;
out vec2 vTexCoords;

// each copy gets its own matrix, the lighting shader stays the same
void main()
{
    vec4 worldPosition = aInstanceModel * vec4(aPosition, 1.0);
    mat3 normalMatrix = transpose(inverse(mat3(aInstanceModel)));
    vWorldPosition = worldPosition.xyz;
    vWorldNormal = normalize(normalMatrix * aNormal);
    vTexCoords = aTexCoords;
    gl_Position = uProjection * uView * worldPosition;
}
