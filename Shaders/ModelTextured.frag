#version 460 core

in vec2 vTexCoords;

uniform sampler2D uDiffuse;
out vec4 FragColour;

// Just show the model's texture here
void main()
{
    FragColour = texture(uDiffuse, vTexCoords);
}