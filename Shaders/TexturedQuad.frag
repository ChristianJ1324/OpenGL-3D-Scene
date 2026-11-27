#version 460 core

in vec3 vColour;
in vec2 vTexCoords;

// The fragment shader can use one image or mix two of them
uniform sampler2D uTextureA;
uniform sampler2D uTextureB;
uniform float uMixRatio;
uniform bool uUseSecondTexture;

out vec4 FragColor;

void main()
{
    // Start with the first image
    vec4 colorA = texture(uTextureA, vTexCoords);

    if (uUseSecondTexture)
    {
        // Blend the two images for the mix example
        vec4 colorB = texture(uTextureB, vTexCoords);
        FragColor = mix(colorA, colorB, uMixRatio);
    }
    else
    {
        FragColor = colorA;
    }
}