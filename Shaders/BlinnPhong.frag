#version 460 core

in vec3 vWorldPosition;
in vec3 vWorldNormal;
in vec2 vTexCoords;

struct PointLight
{
    vec3 position;
    vec3 colour;
    float diffuseStrength;
    float specularStrength;
    float constant;
    float linear;
    float quadratic;
};

struct DirectionalLight
{
    vec3 direction;
    vec3 colour;
    float diffuseStrength;
    float specularStrength;
};

struct SpotLight
{
    vec3 position;
    vec3 direction;
    vec3 colour;
    float diffuseStrength;
    float specularStrength;
    float innerCos;
    float outerCos;
};

const int MAX_POINT_LIGHTS = 8;
uniform PointLight uPointLights[MAX_POINT_LIGHTS];
uniform int uPointLightCount;
uniform DirectionalLight uDirectionalLight;
uniform SpotLight uSpotLight;
uniform bool uDirectionalEnabled;
uniform bool uSpotEnabled;
uniform vec3 uCameraPosition;
uniform vec3 uAmbientColour;
uniform float uAmbientStrength;
uniform float uShininess;
uniform sampler2D uDiffuse;
out vec4 FragColour;

// Work out diffuse and specular the same way for each light type
vec3 CalculateSurfaceLight(vec3 lightDirection, vec3 lightColour,
    float diffuseStrength, float specularStrength,
    vec3 normal, vec3 viewDirection, vec3 surfaceColour)
{
    float diffuseFactor = max(dot(normal, lightDirection), 0.0);
    vec3 diffuse = surfaceColour * lightColour * diffuseStrength * diffuseFactor;
    vec3 specular = vec3(0.0);
    if (diffuseFactor > 0.0)
    {
        vec3 halfwayDirection = normalize(lightDirection + viewDirection);
        float specularFactor = pow(max(dot(normal, halfwayDirection), 0.0), uShininess);
        specular = lightColour * specularStrength * specularFactor;
    }
    return diffuse + specular;
}

// Distance reduces both the diffuse light and the highlight
vec3 CalculatePointLight(int index, vec3 normal, vec3 viewDirection, vec3 surfaceColour)
{
    vec3 toLight = uPointLights[index].position - vWorldPosition;
    float distanceToLight = length(toLight);
    float attenuation = uPointLights[index].constant +
        uPointLights[index].linear * distanceToLight +
        uPointLights[index].quadratic * distanceToLight * distanceToLight;
    return CalculateSurfaceLight(normalize(toLight), uPointLights[index].colour,
        uPointLights[index].diffuseStrength, uPointLights[index].specularStrength,
        normal, viewDirection, surfaceColour) / attenuation;
}

// The direction is where the rays travel, so reverse it to point towards the light
vec3 CalculateDirectionalLight(vec3 normal, vec3 viewDirection, vec3 surfaceColour)
{
    return CalculateSurfaceLight(normalize(-uDirectionalLight.direction), uDirectionalLight.colour,
        uDirectionalLight.diffuseStrength, uDirectionalLight.specularStrength,
        normal, viewDirection, surfaceColour);
}

// The inner cone is full strength, with a fade before the outer edge
vec3 CalculateSpotLight(vec3 normal, vec3 viewDirection, vec3 surfaceColour)
{
    vec3 lightDirection = normalize(uSpotLight.position - vWorldPosition);
    float theta = dot(-lightDirection, normalize(uSpotLight.direction));
    float intensity = clamp((theta - uSpotLight.outerCos) /
        (uSpotLight.innerCos - uSpotLight.outerCos), 0.0, 1.0);
    return CalculateSurfaceLight(lightDirection, uSpotLight.colour,
        uSpotLight.diffuseStrength, uSpotLight.specularStrength,
        normal, viewDirection, surfaceColour) * intensity;
}

// Ambient is added once, rather than once for every light
void main()
{
    vec4 surfaceColour = texture(uDiffuse, vTexCoords);
    vec3 normal = normalize(vWorldNormal);
    vec3 viewDirection = normalize(uCameraPosition - vWorldPosition);
    vec3 light = surfaceColour.rgb * uAmbientColour * uAmbientStrength;
    for (int index = 0; index < uPointLightCount; ++index)
    {
        light += CalculatePointLight(index, normal, viewDirection, surfaceColour.rgb);
    }
    if (uDirectionalEnabled)
    {
        light += CalculateDirectionalLight(normal, viewDirection, surfaceColour.rgb);
    }
    if (uSpotEnabled)
    {
        light += CalculateSpotLight(normal, viewDirection, surfaceColour.rgb);
    }
    FragColour = vec4(light, surfaceColour.a);
}
