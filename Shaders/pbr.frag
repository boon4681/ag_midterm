#version 330 core

in vec3 vWorldPos;
in vec3 vNormal;
in vec2 vUV;

out vec4 FragColor;

uniform vec3 uCamPos;
uniform vec3 uAlbedo;
uniform float uMetallic;
uniform float uRoughness;
uniform float uAO;

uniform int uLightCount;
uniform vec3 uLightPos[4];
uniform vec3 uLightColor[4];

// Spotlight uniforms
uniform vec3 uSpotPos;
uniform vec3 uSpotDir;
uniform vec3 uSpotColor;
uniform float uSpotCutoff;
uniform float uSpotOuterCutoff;

// Debug mode: 0 = final, 1 = diffuse-only, 2 = specular-only
uniform int uDebugMode;

const float PI = 3.14159265359;

float DistributionGGX(vec3 N, vec3 H, float roughness) {
    float a = roughness * roughness;
    float a2 = a * a;
    float NdotH = max(dot(N, H), 0.0);
    float NdotH2 = NdotH * NdotH;

    float denom = (NdotH2 * (a2 - 1.0) + 1.0);
    denom = PI * denom * denom;

    return a2 / max(denom, 0.0000001);
}

float GeometrySchlickGGX(float NdotV, float roughness) {
    float r = (roughness + 1.0);
    float k = (r * r) / 8.0;

    float nom = NdotV;
    float denom = NdotV * (1.0 - k) + k;

    return nom / max(denom, 0.0000001);
}

float GeometrySmith(vec3 N, vec3 V, vec3 L, float roughness) {
    float NdotV = max(dot(N, V), 0.0);
    float NdotL = max(dot(N, L), 0.0);
    float ggx2 = GeometrySchlickGGX(NdotV, roughness);
    float ggx1 = GeometrySchlickGGX(NdotL, roughness);

    return ggx1 * ggx2;
}

vec3 fresnelSchlick(float cosTheta, vec3 F0) {
    return F0 + (1.0 - F0) * pow(clamp(1.0 - cosTheta, 0.0, 1.0), 5.0);
}

void computePBR(vec3 N, vec3 V, vec3 L, vec3 radiance, vec3 F0, out vec3 diffuseOut, out vec3 specularOut) {
    vec3 H = normalize(V + L);

    float NDF = DistributionGGX(N, H, uRoughness);
    float G = GeometrySmith(N, V, L, uRoughness);
    vec3 F = fresnelSchlick(max(dot(H, V), 0.0), F0);

    vec3 numerator = NDF * G * F;
    float denominator = 4.0 * max(dot(N, V), 0.0) * max(dot(N, L), 0.0) + 0.0001;
    vec3 specular = numerator / denominator;

    vec3 kS = F;
    vec3 kD = vec3(1.0) - kS;
    kD *= 1.0 - uMetallic;

    float NdotL = max(dot(N, L), 0.0);

    diffuseOut = kD * uAlbedo / PI * radiance * NdotL;
    specularOut = specular * radiance * NdotL;
}

void main() {
    vec3 N = normalize(vNormal);
    vec3 V = normalize(uCamPos - vWorldPos);

    vec3 F0 = vec3(0.04);
    F0 = mix(F0, uAlbedo, uMetallic);

    vec3 totalDiffuse = vec3(0.0);
    vec3 totalSpecular = vec3(0.0);

    // Point lights
    for(int i = 0; i < uLightCount; ++i) {
        vec3 L = normalize(uLightPos[i] - vWorldPos);
        float distance = length(uLightPos[i] - vWorldPos);
        float attenuation = 1.0 / (distance * distance);
        vec3 radiance = uLightColor[i] * attenuation;

        vec3 diff, spec;
        computePBR(N, V, L, radiance, F0, diff, spec);
        totalDiffuse += diff;
        totalSpecular += spec;
    }

    // Spotlight
    {
        vec3 fragToLight = uSpotPos - vWorldPos;
        float distance = length(fragToLight);
        vec3 L = fragToLight / distance;

        // Spotlight cone attenuation
        float theta = dot(L, normalize(-uSpotDir));
        float epsilon = uSpotCutoff - uSpotOuterCutoff;
        float spotIntensity = clamp((theta - uSpotOuterCutoff) / max(epsilon, 0.0001), 0.0, 1.0);

        float attenuation = 1.0 / (distance * distance);
        vec3 radiance = uSpotColor * attenuation * spotIntensity;

        vec3 diff, spec;
        computePBR(N, V, L, radiance, F0, diff, spec);
        totalDiffuse += diff;
        totalSpecular += spec;
    }

    vec3 skyColor   = vec3(0.10, 0.10, 0.14);
    vec3 groundColor = vec3(0.04, 0.03, 0.03);
    vec3 ambient = mix(groundColor, skyColor, N.y * 0.5 + 0.5) * uAlbedo * uAO;

    vec3 color;
    if(uDebugMode == 1) {
        // Diffuse only
        color = ambient + totalDiffuse;
    } else if(uDebugMode == 2) {
        // Specular only
        color = totalSpecular;
    } else {
        // Final shading
        color = ambient + totalDiffuse + totalSpecular;
    }

    color = color / (color + vec3(1.0));
    // Gamma correction
    color = pow(color, vec3(1.0 / 2.2));

    FragColor = vec4(color, 1.0);
}
