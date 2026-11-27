#version 460 core

uniform vec3 uColour;
out vec4 FragColour;

// Leave the marker at the light's colour, without any lighting or texture
void main()
{
    FragColour = vec4(uColour, 1.0);
}
