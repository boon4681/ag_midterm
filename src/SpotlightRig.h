#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <memory>
#include <vector>
#include "Object.h"

struct JointInfo
{
    Object **node = nullptr;
    glm::vec3  localAxis = glm::vec3(0.0f);
    float      minDeg = -360.0f;
    float      maxDeg = 360.0f;

    glm::vec3 pos = glm::vec3(0.0f);
    glm::vec3 axis = glm::vec3(0.0f);
    float     angle = 0.0f;
    int       index = 0;
};

struct SpotlightRig : public Object
{
    Object *base = nullptr;
    Object *upperArm = nullptr;
    Object *forearm = nullptr;
    Object *headBase = nullptr;
    Object *head = nullptr;
    Object *bulb = nullptr;

    // Geometry dimensions
    float baseHeight = 0.35f;
    float baseSize = 1.8f;
    float upperArmLen = 4.0f;
    float forearmLen = 2.0f;
    float headSize = 2.0f;
    float headThickSize = 0.4f;
    float armThickness = 0.35f;

    // Derived light properties
    glm::vec3 lightOffset = glm::vec3(0.0f, -0.5f, 0.0f);
    glm::vec3 lightPos = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 lightDir = glm::vec3(0.0f, -1.0f, 0.0f);

    static const int JOINT_COUNT = 4;

    JointInfo joints[JOINT_COUNT];

    void initJoints()
    {
        joints[0] = { &base,     {0,1,0},     0.0f,    0.0f };  // base yaw
        joints[1] = { &upperArm, {0,1,0},  -120.0f,  120.0f };  // upperArm yaw
        joints[2] = { &forearm,  {1,0,0},     0.0f,  160.0f };  // forearm pitch
        joints[3] = { &headBase, {1,0,0},   0.0f,   120.0f };
    }

    void init(std::shared_ptr<MeshGL> cubeMesh, std::shared_ptr<MeshGL> sphere, PBRShader *pbr)
    {
        pbrShader = pbr;

        Material baseMat;
        baseMat.albedo = glm::vec3(0.12f, 0.12f, 0.13f);
        baseMat.metallic = 0.95f;
        baseMat.roughness = 0.2f;
        baseMat.ao = 1.0f;

        Material armMat;
        armMat.albedo = glm::vec3(0.45f, 0.44f, 0.42f);
        armMat.metallic = 0.85f;
        armMat.roughness = 0.25f;
        armMat.ao = 1.0f;

        Material jointMat;
        jointMat.albedo = glm::vec3(0.85f, 0.45f, 0.08f);
        jointMat.metallic = 0.6f;
        jointMat.roughness = 0.4f;
        jointMat.ao = 1.0f;

        Material headMat;
        headMat.albedo = glm::vec3(0.15f, 0.42f, 0.18f);
        headMat.metallic = 0.7f;
        headMat.roughness = 0.3f;
        headMat.ao = 1.0f;

        Material headInnerMat;
        headInnerMat.albedo = glm::vec3(0.85f, 0.82f, 0.75f);
        headInnerMat.metallic = 0.95f;
        headInnerMat.roughness = 0.15f;
        headInnerMat.ao = 1.0f;

        Material bulbMat;
        bulbMat.albedo = glm::vec3(1.0f, 0.95f, 0.7f);
        bulbMat.metallic = 0.0f;
        bulbMat.roughness = 0.1f;
        bulbMat.ao = 3.0f;

        base = addObject<Object>(*this);
        base->mesh = cubeMesh;
        base->position = glm::vec3(0.0f, baseHeight * 0.5f, 0.0f);
        base->scale = glm::vec3(baseSize, baseHeight, baseSize);
        base->material = baseMat;

        {
            auto trim = addObject<Object>(*base);
            trim->mesh = cubeMesh;
            trim->position = glm::vec3(0.0f, baseHeight * 0.5f, 0.0f);
            trim->scale = glm::vec3(baseSize * 0.85f, 0.08f, baseSize * 0.85f);
            trim->material = jointMat;
        }

        {
            auto joint = addObject<Object>(*base);
            joint->mesh = cubeMesh;
            joint->position = glm::vec3(0.0f, baseHeight * 0.5f, 0.0f);
            joint->scale = glm::vec3(0.5f);
            joint->material = jointMat;
        }

        upperArm = addObject<Object>(*base);
        upperArm->mesh = cubeMesh;
        upperArm->position = glm::vec3(0.0f, baseHeight * 0.5f + 0.15f, 0.0f);
        upperArm->meshOffset = glm::vec3(0.0f, upperArmLen * 0.5f, 0.0f);
        upperArm->scale = glm::vec3(armThickness, upperArmLen, armThickness);
        upperArm->material = armMat;

        {
            auto joint = addObject<Object>(*upperArm);
            joint->mesh = cubeMesh;
            joint->position = glm::vec3(0.0f, upperArmLen, 0.0f);
            joint->scale = glm::vec3(0.5f);
            joint->material = jointMat;
        }

        forearm = addObject<Object>(*upperArm);
        forearm->mesh = cubeMesh;
        forearm->position = glm::vec3(0.0f, upperArmLen, 0.0f);
        forearm->meshOffset = glm::vec3(0.0f, forearmLen * 0.5f, 0.0f);
        forearm->scale = glm::vec3(armThickness, forearmLen, armThickness);
        forearm->material = armMat;

        headBase = addObject<Object>(*forearm);
        headBase->mesh = cubeMesh;
        headBase->position = glm::vec3(0.0f, forearmLen, 0.0f);
        headBase->scale = glm::vec3(0.5f, 0.5f, 0.5f);
        headBase->material = jointMat;

        head = addObject<Object>(*headBase);
        head->mesh = cubeMesh;
        head->position = glm::vec3(0.0f, 0.15f, 0.0f);
        head->meshOffset = glm::vec3(0.0f, headThickSize * 0.5f, 0.0f);
        head->scale = glm::vec3(headSize, 0.12f, headSize);
        head->material = headMat;

        float wallH = headThickSize * 1.8f;
        float wallThick = 0.1f;
        float shadeOff = headSize * 0.5f;
        {
            auto deco = addObject<Object>(*headBase);
            deco->mesh = cubeMesh;
            deco->position = glm::vec3(shadeOff, 0.15f + wallH * 0.5f, 0.0f);
            deco->scale = glm::vec3(wallThick, wallH, headSize);
            deco->material = headMat;
        }
        {
            auto deco = addObject<Object>(*headBase);
            deco->mesh = cubeMesh;
            deco->position = glm::vec3(-shadeOff, 0.15f + wallH * 0.5f, 0.0f);
            deco->scale = glm::vec3(wallThick, wallH, headSize);
            deco->material = headMat;
        }
        {
            auto deco = addObject<Object>(*headBase);
            deco->mesh = cubeMesh;
            deco->position = glm::vec3(0.0f, 0.15f + wallH * 0.5f, shadeOff);
            deco->scale = glm::vec3(headSize, wallH, wallThick);
            deco->material = headMat;
        }
        {
            auto deco = addObject<Object>(*headBase);
            deco->mesh = cubeMesh;
            deco->position = glm::vec3(0.0f, 0.15f + wallH * 0.5f, -shadeOff);
            deco->scale = glm::vec3(headSize, wallH, wallThick);
            deco->material = headMat;
        }

        {
            auto inner = addObject<Object>(*headBase);
            inner->mesh = cubeMesh;
            inner->position = glm::vec3(0.0f, 0.15f + wallH * 0.35f, 0.0f);
            inner->scale = glm::vec3(headSize * 0.85f, 0.06f, headSize * 0.85f);
            inner->material = headInnerMat;
        }

        bulb = addObject<Object>(*head);
        bulb->mesh = sphere;
        bulb->position = glm::vec3(0.0f, 0.3f, 0.0f);
        bulb->scale = glm::vec3(0.35f);
        bulb->material = bulbMat;

        chain = { base, upperArm, forearm, headBase, head, bulb };
        initJoints();
    }

    float getJointAngle(int i) const
    {
        if (i < 0 || i >= JOINT_COUNT) return 0.0f;
        Object *node = *joints[i].node;
        if (!node) return 0.0f;
        return glm::dot(node->rotation, joints[i].localAxis);
    }

    void setJointAngle(int i, float deg)
    {
        if (i < 0 || i >= JOINT_COUNT) return;
        const JointInfo &j = joints[i];
        Object *node = *j.node;
        if (!node) return;
        deg = glm::clamp(deg, j.minDeg, j.maxDeg);
        node->rotation += (deg - glm::dot(node->rotation, j.localAxis)) * j.localAxis;
    }

    void reset()
    {
        for (int i = 0; i < JOINT_COUNT; ++i)
        {
            setJointAngle(i, 0.0f);
        }
    }

    std::vector<Object *> chain;

    std::vector<glm::mat4> computeFrames(const glm::mat4 &parentWorld = glm::mat4(1.0f)) const
    {
        std::vector<glm::mat4> frames(chain.size());
        glm::mat4 m = parentWorld * getLocalFrame();
        for (size_t i = 0; i < chain.size(); ++i)
        {
            m = m * chain[i]->getLocalFrame();
            frames[i] = m;
        }
        return frames;
    }

    glm::vec3 getEndEffectorPos(const glm::mat4 &parentWorld = glm::mat4(1.0f)) const
    {
        if (chain.empty()) return glm::vec3(0.0f);
        auto frames = computeFrames(parentWorld);
        return glm::vec3(frames.back()[3]);
    }

    void updateJoints(const glm::mat4 &parentWorld = glm::mat4(1.0f))
    {
        auto cf = computeFrames(parentWorld);

        for (int i = 0; i < JOINT_COUNT; ++i)
        {
            joints[i].pos = glm::vec3(cf[i][3]);
            joints[i].axis = (i > 0)
                ? glm::normalize(glm::vec3(cf[i - 1] * glm::vec4(joints[i].localAxis, 0.0f)))
                : joints[i].localAxis;
            joints[i].angle = getJointAngle(i);
            joints[i].index = i;
        }
    }

    void updateLight(const glm::mat4 &parentWorld = glm::mat4(1.0f))
    {
        auto cf = computeFrames(parentWorld);
        lightPos = glm::vec3(cf.back() * glm::vec4(lightOffset, 1.0f));
        lightDir = glm::normalize(glm::vec3(cf.back() * glm::vec4(0, 1, 0, 0)));
    }

    void drawAxes(std::shared_ptr<MeshGL> cubeMesh, const glm::mat4 &parentWorld = glm::mat4(1.0f))
    {
        if (!pbrShader || !cubeMesh) return;

        float axisLen = 1.0f;
        float axisThick = 0.05f;

        auto drawAxis = [&](const glm::mat4 &frame, const glm::vec3 &dir, const glm::vec3 &color)
            {
                glm::mat4 m = frame * glm::translate(glm::mat4(1.0f), dir * axisLen * 0.5f);
                glm::vec3 scl(axisThick);
                if (dir.x != 0.0f) scl.x = axisLen;
                if (dir.y != 0.0f) scl.y = axisLen;
                if (dir.z != 0.0f) scl.z = axisLen;
                m = m * glm::scale(glm::mat4(1.0f), scl);
                glUniformMatrix4fv(pbrShader->uModel, 1, GL_FALSE, &m[0][0]);
                glUniform3f(pbrShader->uAlbedo, color.x, color.y, color.z);
                glUniform1f(pbrShader->uMetallic, 0.0f);
                glUniform1f(pbrShader->uRoughness, 1.0f);
                glBindVertexArray(cubeMesh->VAO);
                glDrawElements(GL_TRIANGLES, cubeMesh->indexCount, GL_UNSIGNED_INT, 0);
            };

        glm::vec3 red(1, 0, 0), green(0, 1, 0), blue(0, 0, 1);
        auto cf = computeFrames(parentWorld);

        for (size_t i = 0; i < cf.size(); ++i)
        {
            drawAxis(cf[i], glm::vec3(1, 0, 0), red);
            drawAxis(cf[i], glm::vec3(0, 1, 0), green);
            drawAxis(cf[i], glm::vec3(0, 0, 1), blue);
        }
    }
};
