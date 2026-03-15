#pragma once
#include <string>
#include <cmath>
#include <vector>
#include <cstdio>

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Libs/Shader.h"

#include "Utils/MeshHelper.h"
#include "Utils/Helper.h"

#include "Constant.h"
#include "Resource.h"
#include "Object.h"
#include "Keyboard.h"
#include "SpotlightRig.h"
#include "IKSolver.h"

struct MovingTarget : public Object
{
    float orbitAngle = 0.0f;
    glm::vec3 nudge = glm::vec3(0.0f);

    float orbitRadius = 8.5f;
    float orbitSpeed = 0.9f;
    float orbitY = 0.0f;
    float nudgeSpeed = 3.0f;

    void sync()
    {
        position = glm::vec3(orbitRadius * std::cos(orbitAngle), orbitY, orbitRadius * std::sin(orbitAngle)) + nudge;
    }

    void init(std::shared_ptr<MeshGL> meshRef)
    {
        mesh = std::move(meshRef);
        scale *= 0.2f;
        material.albedo = toLinearColorSpace(glm::vec3(1.0f, 0.85f, 0.05f));
        material.metallic = 0.0f;
        material.roughness = 0.12f;
        material.ao = 1.0f;
        sync();
    }

    void reset()
    {
        orbitAngle = 0.0f;
        nudge = glm::vec3(0.0f);
        sync();
    }

    void update(float dt, GLFWwindow *w) override
    {
        orbitAngle += orbitSpeed * dt;
        float ns = nudgeSpeed * dt;
        if (glfwGetKey(w, GLFW_KEY_J) == GLFW_PRESS) nudge.x -= ns;
        if (glfwGetKey(w, GLFW_KEY_L) == GLFW_PRESS) nudge.x += ns;
        if (glfwGetKey(w, GLFW_KEY_I) == GLFW_PRESS) nudge.y += ns;
        if (glfwGetKey(w, GLFW_KEY_K) == GLFW_PRESS) nudge.y -= ns;
        if (glfwGetKey(w, GLFW_KEY_U) == GLFW_PRESS) nudge.z -= ns;
        if (glfwGetKey(w, GLFW_KEY_O) == GLFW_PRESS) nudge.z += ns;
        sync();
    }
};

struct Scene
{
    Object root;
    MovingTarget *target = nullptr;
    PBRShader *pbrShader = nullptr;

    std::shared_ptr<MeshGL> sphereMesh;
    std::shared_ptr<MeshGL> planeMesh;
    std::shared_ptr<MeshGL> targetMesh;
    std::shared_ptr<MeshGL> cubeMesh;

    // Spotlight rig
    SpotlightRig *rig = nullptr;

    // IK state
    int solverType = SOLVER_CCD;
    bool solverEnabled = true;
    float lambda = 0.5f;
    float maxStep = 10.0f;
    int   iterations = 10;

    // Debug
    int  debugMode = 0; // 0=final, 1=diffuse, 2=specular
    bool showAxes = false;

    // Unreachable target clamping
    bool clampUnreachable = true;

    const int   rows = 2;
    const int   cols = 3;
    const float spacing = 2.5f;
    const float groundY = -4.0f;
    const float sphereR = 1.0f;

    const float matMetallic[2] = { 0.0f, 1.0f };
    const float matRoughness[3] = { 0.1f, 0.4f, 0.8f };

    void init(PBRShader *pbr)
    {
        pbrShader = pbr;
        root.pbrShader = pbr;
        sphereMesh = std::make_shared<MeshGL>(makeSphere(32, 64));
        planeMesh = std::make_shared<MeshGL>(makePlane(20.0f, 20.0f));
        targetMesh = std::make_shared<MeshGL>(makeSphere(32, 64));
        cubeMesh = std::make_shared<MeshGL>(makeCube());

        // Material test
        auto sphereGrid = addObject<Object>(root);

        const float startX = -0.5f * (cols - 1) * spacing;
        const float startZ = -0.5f * (rows - 1) * spacing;
        glm::vec3 alb = toLinearColorSpace(glm::vec3(0.95f, 0.0f, 0.0f));

        for (int r = 0; r < rows; ++r)
        {
            for (int c = 0; c < cols; ++c)
            {
                auto s = addObject<Object>(*sphereGrid);

                float x = startX + c * spacing;
                float z = startZ + (rows - 1 - r) * spacing;

                s->mesh = sphereMesh;
                s->position = glm::vec3(x, groundY + sphereR, z);
                s->material.albedo = alb;
                s->material.metallic = matMetallic[r];
                s->material.roughness = matRoughness[c];
                s->material.ao = 1.0f;
            }
        }

        // Ground plane
        auto ground = addObject<Object>(root);
        ground->mesh = planeMesh;
        ground->position = glm::vec3(0.0f, groundY, 0.0f);
        ground->material.albedo = toLinearColorSpace(glm::vec3(0.3f, 0.3f, 0.3f));
        ground->material.metallic = 0.1f;
        ground->material.roughness = 0.9f;
        ground->material.ao = 1.0f;

        // Moving target
        target = addObject<MovingTarget>(root);
        target->init(targetMesh);

        // Spotlight rig
        rig = addObject<SpotlightRig>(root);
        rig->position = glm::vec3(-8.0f, groundY, -8.0f);
        rig->init(cubeMesh, sphereMesh, pbr);
    }

    void handleInput(float dt, GLFWwindow *w)
    {
        bool changed = false;

        if (Keyboard::pressedOnce(w, GLFW_KEY_C))
        {
            solverType = SOLVER_CCD;
        }
        if (Keyboard::pressedOnce(w, GLFW_KEY_V))
        {
            solverType = SOLVER_DLS;
        }

        if (glfwGetKey(w, GLFW_KEY_LEFT_BRACKET) == GLFW_PRESS)
        {
            lambda = std::max(0.01f, lambda - 0.5f * dt);
        }
        if (glfwGetKey(w, GLFW_KEY_RIGHT_BRACKET) == GLFW_PRESS)
        {
            lambda += 0.5f * dt;
        }

        if (glfwGetKey(w, GLFW_KEY_COMMA) == GLFW_PRESS)
        {
            maxStep = std::max(0.5f, maxStep - 5.0f * dt);
        }
        if (glfwGetKey(w, GLFW_KEY_PERIOD) == GLFW_PRESS)
        {
            maxStep += 5.0f * dt;
        }

        if (glfwGetKey(w, GLFW_KEY_MINUS) == GLFW_PRESS)
        {
            iterations = std::max(1, iterations - 1);
        }
        if (glfwGetKey(w, GLFW_KEY_EQUAL) == GLFW_PRESS)
        {
            iterations = std::min(100, iterations + 1);
        }

        if (Keyboard::pressedOnce(w, GLFW_KEY_T))
        {
            solverEnabled = !solverEnabled;
        }

        if (Keyboard::pressedOnce(w, GLFW_KEY_R))
        {
            rig->reset();
            if (target) target->reset();
        }

        if (Keyboard::pressedOnce(w, GLFW_KEY_X))
        {
            showAxes = !showAxes;
        }

        if (Keyboard::pressedOnce(w, GLFW_KEY_1))
        {
            debugMode = 0;
        }
        if (Keyboard::pressedOnce(w, GLFW_KEY_2))
        {
            debugMode = 1;
        }
        if (Keyboard::pressedOnce(w, GLFW_KEY_3))
        {
            debugMode = 2;
        }

        if (Keyboard::pressedOnce(w, GLFW_KEY_P))
        {
            clampUnreachable = !clampUnreachable;
        }
    }

    void update(float dt, GLFWwindow *w)
    {
        handleInput(dt, w);

        if (target)
        {
            target->update(dt, w);
        }

        // IK solving
        if (solverEnabled && target)
        {
            glm::vec3 goalPos = target->position;

            if (clampUnreachable)
            {
                auto frames = rig->computeFrames();
                glm::vec3 armRoot = glm::vec3(frames[1][3]);
                float totalReach = rig->upperArmLen + rig->forearmLen + 0.15f + 0.3f;
                glm::vec3 toTarget = goalPos - armRoot;
                float dist = glm::length(toTarget);
                if (dist > totalReach && dist > 1e-6f)
                {
                    goalPos = armRoot + glm::normalize(toTarget) * totalReach;
                }
            }

            if (solverType == SOLVER_CCD)
            {
                solveCCD(*rig, goalPos, maxStep, iterations);
            }
            else
            {
                solveDLS(*rig, goalPos, lambda, maxStep, iterations);
            }
        }

        rig->updateLight();

        const char *sn = (solverType == SOLVER_CCD) ? "CCD" : "DLS";
        char title[128];
        std::snprintf(title, sizeof(title), "ACG Midterm | Solver: %s %s | lambda=%.2f  step=%.1f  iter=%d | Clamp=%s", sn, solverEnabled ? "ON" : "OFF", lambda, maxStep, (int)iterations, clampUnreachable ? "ON" : "OFF");
        glfwSetWindowTitle(w, title);
    }

    void draw()
    {
        glUniform1i(pbrShader->uDebugMode, debugMode);

        glUniform1i(pbrShader->uLightCount, 0);

        glUniform3fv(pbrShader->uSpotPos, 1, &rig->lightPos[0]);
        glUniform3fv(pbrShader->uSpotDir, 1, &rig->lightDir[0]);
        glm::vec3 spotColor(200.0f, 185.0f, 160.0f);
        glUniform3fv(pbrShader->uSpotColor, 1, &spotColor[0]);
        float innerAngle = glm::cos(glm::radians(30.0f));
        float outerAngle = glm::cos(glm::radians(50.0f));
        glUniform1f(pbrShader->uSpotCutoff, innerAngle);
        glUniform1f(pbrShader->uSpotOuterCutoff, outerAngle);
        root.draw();

        if (showAxes)
        {
            rig->drawAxes(cubeMesh);
        }
    }

    void destroy()
    {
        root.destroy();
        rig = nullptr;
        target = nullptr;
    }
};
