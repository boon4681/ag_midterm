#pragma once
#include "Utils/ShaderProgram.h"

struct PBRShader : ShaderProgram
{
    UNIFORM(uModel)
    UNIFORM(uView)
    UNIFORM(uProj)
    UNIFORM(uCamPos)
    UNIFORM(uAlbedo)
    UNIFORM(uMetallic)
    UNIFORM(uRoughness)
    UNIFORM(uAO)
    UNIFORM(uLightCount)
    UNIFORM(uSpotPos)
    UNIFORM(uSpotDir)
    UNIFORM(uSpotColor)
    UNIFORM(uSpotCutoff)
    UNIFORM(uSpotOuterCutoff)
    UNIFORM(uDebugMode)

    void init()
    {
        CreateFromFiles("Shaders/pbr.vert", "Shaders/pbr.frag");
        BIND(uModel)
        BIND(uView)
        BIND(uProj)
        BIND(uCamPos)
        BIND(uAlbedo)
        BIND(uMetallic)
        BIND(uRoughness)
        BIND(uAO)
        BIND(uLightCount)
        BIND(uSpotPos)
        BIND(uSpotDir)
        BIND(uSpotColor)
        BIND(uSpotCutoff)
        BIND(uSpotOuterCutoff)
        BIND(uDebugMode)
    }
};
