#pragma once
#include <iostream>
#include <vector>
#include <cmath>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Libs/Window.h"
#include "Libs/Shader.h"

struct MeshGL
{
    GLuint VAO = 0, VBO = 0, EBO = 0;
    GLsizei indexCount = 0;

    void destroy()
    {
        if (EBO) glDeleteBuffers(1, &EBO);
        if (VBO) glDeleteBuffers(1, &VBO);
        if (VAO) glDeleteVertexArrays(1, &VAO);
        VAO = VBO = EBO = 0;
        indexCount = 0;
    }
};

static MeshGL buildMesh(const std::vector<float> &v, const std::vector<unsigned> &idx)
{
    MeshGL m;
    glGenVertexArrays(1, &m.VAO);
    glBindVertexArray(m.VAO);
    glGenBuffers(1, &m.VBO);
    glBindBuffer(GL_ARRAY_BUFFER, m.VBO);
    glBufferData(GL_ARRAY_BUFFER, v.size() * 4, v.data(), GL_STATIC_DRAW);
    glGenBuffers(1, &m.EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m.EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, idx.size() * 4, idx.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 32, (void *)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 32, (void *)12);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 32, (void *)24);
    glEnableVertexAttribArray(2);
    glBindVertexArray(0);
    m.indexCount = (GLsizei)idx.size();
    return m;
}

static MeshGL makeSphere(int stacks = 32, int slices = 64)
{
    std::vector<float> v;
    std::vector<unsigned int> idx;
    v.reserve((stacks + 1) * (slices + 1) * 8);
    const float PI = 3.14159265358979323846f;
    for (int i = 0; i <= stacks; ++i)
    {
        float t = float(i) / float(stacks);
        float phi = t * PI;
        for (int j = 0; j <= slices; ++j)
        {
            float s = float(j) / float(slices);
            float theta = s * 2.0f * PI;
            float x = std::sin(phi) * std::cos(theta);
            float y = std::cos(phi);
            float z = std::sin(phi) * std::sin(theta);
            glm::vec3 pos(x, y, z);
            glm::vec3 n = glm::normalize(pos);
            glm::vec2 uv(s, 1.0f - t);
            v.push_back(pos.x);
            v.push_back(pos.y);
            v.push_back(pos.z);
            v.push_back(n.x);
            v.push_back(n.y);
            v.push_back(n.z);
            v.push_back(uv.x);
            v.push_back(uv.y);
        }
    }

    const int ring = slices + 1;
    for (int i = 0; i < stacks; ++i)
    {
        for (int j = 0; j < slices; ++j)
        {
            int a = i * ring + j;
            int b = (i + 1) * ring + j;
            int c = (i + 1) * ring + (j + 1);
            int d = i * ring + (j + 1);
            idx.push_back(a);
            idx.push_back(b);
            idx.push_back(c);
            idx.push_back(a);
            idx.push_back(c);
            idx.push_back(d);
        }
    }
    return buildMesh(v, idx);
}

static MeshGL makePlane(float width = 10.0f, float depth = 10.0f)
{
    std::vector<float> v = {
        -width, 0.0f, -depth,  0.0f, 1.0f, 0.0f,   0.0f, 1.0f,
         width, 0.0f, -depth,  0.0f, 1.0f, 0.0f,   1.0f, 1.0f,
         width, 0.0f,  depth,  0.0f, 1.0f, 0.0f,   1.0f, 0.0f,
        -width, 0.0f,  depth,  0.0f, 1.0f, 0.0f,   0.0f, 0.0f
    };
    std::vector<unsigned int> idx = {
        0, 2, 1,
        0, 3, 2
    };
    return buildMesh(v, idx);
}

static MeshGL makeCube()
{
    const glm::vec3 N[] = { {0, 0, 1}, {0, 0, -1}, {0, 1, 0}, {0, -1, 0}, {1, 0, 0}, {-1, 0, 0} };
    const glm::vec3 U[] = { {1, 0, 0}, {-1, 0, 0}, {1, 0, 0}, {1, 0, 0}, {0, 0, -1}, {0, 0, 1} };
    const glm::vec3 V[] = { {0, 1, 0}, {0, 1, 0}, {0, 0, -1}, {0, 0, 1}, {0, 1, 0}, {0, 1, 0} };
    std::vector<float> verts;
    std::vector<unsigned> idx;
    for (int f = 0; f < 6; f++)
    {
        glm::vec3 n = N[f], u = U[f], v = V[f];
        glm::vec3 c = n * 0.5f;
        glm::vec3 p[] = { c - u * 0.5f - v * 0.5f, c + u * 0.5f - v * 0.5f, c + u * 0.5f + v * 0.5f, c - u * 0.5f + v * 0.5f };
        for (int i = 0; i < 4; i++)
        {
            verts.insert(verts.end(), { p[i].x, p[i].y, p[i].z, n.x, n.y, n.z, (i == 1 || i == 2) ? 1.f : 0.f, (i >= 2) ? 1.f : 0.f });
        }
        unsigned b = f * 4;
        idx.insert(idx.end(), { b, b + 1, b + 2, b, b + 2, b + 3 });
    }
    return buildMesh(verts, idx);
}
