#version 460 core

// The quad sends over a position colour and texture coordinates
layout (location = 0) in vec3 aPosition;
layout (location = 1) in vec3 aColour;
layout (location = 2) in vec2 aTexCoords;

// The same matrix setup as the first assignment with a camera added
uniform mat4 uProjection;
uniform mat4 uView;
uniform mat4 uModel;

// These change which part of the image the example uses
uniform vec2 uUVScale;
uniform vec2 uUVOffset;
uniform bool uFlipHorizontal;

// Pass the chosen texture coordinates along to the fragment shader
out vec3 vColour;
out vec2 vTexCoords;

void main()
{
    // Put the quad in the scene then pass it through the camera
    gl_Position = uProjection * uView * uModel * vec4(aPosition, 1.0);

    vColour = aColour;

    // Reverse U for the horizontal flip example
    vec2 mappedCoords = aTexCoords;
    if (uFlipHorizontal)
    {
        mappedCoords.x = 1.0 - mappedCoords.x;
    }

    // Scale is used for tiling or sheet cells and offset picks the cell
    vTexCoords = (mappedCoords * uUVScale) + uUVOffset;
}