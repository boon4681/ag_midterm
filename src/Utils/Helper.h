#pragma once
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

static glm::vec3 toLinearColorSpace(glm::vec3 c)
{
    return glm::vec3(std::pow(c.x, 2.2f), std::pow(c.y, 2.2f), std::pow(c.z, 2.2f));
};

static glm::vec3 projectOntoPlane(const glm::vec3 &v, const glm::vec3 &axis)
{
    glm::vec3 ax = glm::normalize(axis);
    return v - glm::dot(v, ax) * ax;
}

static float signedAngleAroundAxis(const glm::vec3 &a, const glm::vec3 &b, const glm::vec3 &axis)
{
    glm::vec3 aa = glm::normalize(a);
    glm::vec3 bb = glm::normalize(b);
    glm::vec3 ax = glm::normalize(axis);

    float cosang = glm::clamp(glm::dot(aa, bb), -1.0f, 1.0f);
    float ang = std::acos(cosang);

    float s = glm::dot(ax, glm::cross(aa, bb));
    if (s < 0.0f) ang = -ang;
    return ang;
}
