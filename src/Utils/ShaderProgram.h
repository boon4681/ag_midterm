#pragma once
#include "Libs/Shader.h"

#define UNIFORM(name) GLuint name = 0;
#define BIND(name)    name = GetUniformLocation(#name);

struct ShaderProgram : public Shader {};
