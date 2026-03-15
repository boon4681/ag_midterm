#pragma once
#include <cmath>
#include <algorithm>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Utils/Helper.h"
#include "SpotlightRig.h"

static void solveCCD(SpotlightRig &rig, const glm::vec3 &target, float maxStep, int iterations)
{
    const float gain = 0.75f;
    const float maxDelta = glm::radians(1.0f);

    for (int iter = 0; iter < iterations; ++iter)
    {
        rig.updateJoints();
        glm::vec3 endPos = rig.getEndEffectorPos();

        for (int j = SpotlightRig::JOINT_COUNT - 1; j >= 0; --j)
        {
            const auto &jt = rig.joints[j];

            glm::vec3 vEnd = endPos - jt.pos;
            glm::vec3 vTar = target - jt.pos;

            glm::vec3 pEnd = projectOntoPlane(vEnd, jt.axis);
            glm::vec3 pTar = projectOntoPlane(vTar, jt.axis);

            if (glm::length(pEnd) > 1e-5f && glm::length(pTar) > 1e-5f)
            {
                float d = signedAngleAroundAxis(pEnd, pTar, jt.axis);
                d = glm::clamp(d * gain, -maxDelta, maxDelta);
                rig.setJointAngle(jt.index, jt.angle + glm::degrees(d));
            }

            endPos = rig.getEndEffectorPos();
        }
    }
}

static void solveDLS(SpotlightRig &rig, const glm::vec3 &target, float lambda, float maxStep, int iterations)
{
    const int N = SpotlightRig::JOINT_COUNT;

    for (int iter = 0; iter < iterations; ++iter)
    {
        rig.updateJoints();
        glm::vec3 ee = rig.getEndEffectorPos();
        glm::vec3 error = target - ee;

        if (glm::length(error) < 1e-5f)  break;

        glm::vec3 J[N];
        for (int i = 0; i < N; ++i)
        {
            J[i] = glm::cross(rig.joints[i].axis, ee - rig.joints[i].pos);
        }

        float A[3][3] = {};
        for (int r = 0; r < 3; ++r)
        {
            for (int c = 0; c < 3; ++c)
            {
                float sum = 0.0f;
                for (int k = 0; k < N; ++k)
                {
                    sum += J[k][r] * J[k][c];
                }
                A[r][c] = sum;
            }
        }

        float l2 = lambda * lambda;
        A[0][0] += l2;
        A[1][1] += l2;
        A[2][2] += l2;

        float det = 0;
        det += A[0][0] * (A[1][1] * A[2][2] - A[1][2] * A[2][1]);
        det -= A[0][1] * (A[1][0] * A[2][2] - A[1][2] * A[2][0]);
        det += A[0][2] * (A[1][0] * A[2][1] - A[1][1] * A[2][0]);

        if (std::abs(det) < 1e-10f)
        {
            continue;
        }

        float invDet = 1.0f / det;
        float e[3] = { error.x, error.y, error.z };
        float x[3];

        x[0] = (A[1][1] * A[2][2] - A[1][2] * A[2][1]) * e[0];
        x[0] += (A[0][2] * A[2][1] - A[0][1] * A[2][2]) * e[1];
        x[0] += (A[0][1] * A[1][2] - A[0][2] * A[1][1]) * e[2];
        x[0] *= invDet;

        x[1] = (A[1][2] * A[2][0] - A[1][0] * A[2][2]) * e[0];
        x[1] += (A[0][0] * A[2][2] - A[0][2] * A[2][0]) * e[1];
        x[1] += (A[0][2] * A[1][0] - A[0][0] * A[1][2]) * e[2];
        x[1] *= invDet;

        x[2] = (A[1][0] * A[2][1] - A[1][1] * A[2][0]) * e[0];
        x[2] += (A[0][1] * A[2][0] - A[0][0] * A[2][1]) * e[1];
        x[2] += (A[0][0] * A[1][1] - A[0][1] * A[1][0]) * e[2];
        x[2] *= invDet;

        glm::vec3 xv(x[0], x[1], x[2]);

        float ds[N];
        float currentMaxStep = 0.0f;

        for (int i = 0; i < N; ++i)
        {
            ds[i] = glm::degrees(glm::dot(J[i], xv));
            currentMaxStep = std::max(currentMaxStep, std::abs(ds[i]));
        }

        float scale = 1.0f;
        if (currentMaxStep > maxStep)
        {
            scale = maxStep / currentMaxStep;
        }

        for (int i = 0; i < N; ++i)
        {
            rig.setJointAngle(rig.joints[i].index, rig.joints[i].angle + (ds[i] * scale));
        }
    }
}
