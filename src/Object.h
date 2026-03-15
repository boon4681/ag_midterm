#pragma once
#include <string>
#include <vector>
#include <memory>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Utils/MeshHelper.h"
#include "Resource.h"

struct Material
{
    glm::vec3 albedo = glm::vec3(1.0f);
    float     metallic = 0.0f;
    float     roughness = 0.5f;
    float     ao = 1.0f;
};

struct Object
{
    std::string         name;
    std::shared_ptr<MeshGL> mesh;
    glm::vec3           position = glm::vec3(0.0f);
    glm::vec3           rotation = glm::vec3(0.0f); // euler
    glm::vec3           scale = glm::vec3(1.0f);
    glm::vec3           meshOffset = glm::vec3(0.0f); // offset mesh from origin
    Material            material;
    PBRShader *pbrShader = nullptr;
    std::vector<std::unique_ptr<Object>> children;

    Object() = default;
    Object(const Object &) = delete;
    Object &operator=(const Object &) = delete;
    Object(Object &&) noexcept = default;
    Object &operator=(Object &&) noexcept = default;

    virtual ~Object() = default;

    glm::mat4 getLocalFrame() const
    {
        glm::mat4 m(1.0f);
        m = glm::translate(m, position);
        m = glm::rotate(m, glm::radians(rotation.y), glm::vec3(0, 1, 0));
        m = glm::rotate(m, glm::radians(rotation.x), glm::vec3(1, 0, 0));
        m = glm::rotate(m, glm::radians(rotation.z), glm::vec3(0, 0, 1));
        return m;
    }

    glm::mat4 getLocalMatrix() const
    {
        return getLocalFrame() * glm::scale(glm::mat4(1.0f), scale);
    }

    glm::mat4 getWorldMatrix(const glm::mat4 &parentWorld) const
    {
        return parentWorld * getLocalMatrix();
    }

    virtual void draw(const glm::mat4 &parentWorld = glm::mat4(1.0f))
    {
        if (pbrShader == nullptr) return;

        glm::mat4 hierWorld = parentWorld * getLocalFrame();
        glm::mat4 drawWorld = hierWorld * glm::translate(glm::mat4(1.0f), meshOffset) * glm::scale(glm::mat4(1.0f), scale);

        if (mesh && mesh->VAO)
        {
            glUniformMatrix4fv(pbrShader->uModel, 1, GL_FALSE, &drawWorld[0][0]);
            glUniform3f(pbrShader->uAlbedo, material.albedo.x, material.albedo.y, material.albedo.z);
            glUniform1f(pbrShader->uMetallic, material.metallic);
            glUniform1f(pbrShader->uRoughness, material.roughness);
            glUniform1f(pbrShader->uAO, material.ao);
            glBindVertexArray(mesh->VAO);
            glDrawElements(GL_TRIANGLES, mesh->indexCount, GL_UNSIGNED_INT, 0);
        }

        for (auto &child : children)
        {
            child->draw(hierWorld);
        }
    }

    virtual void update(float dt, GLFWwindow *w)
    {
        for (auto &child : children)
        {
            child->update(dt, w);
        }
    }

    void addChild(std::unique_ptr<Object> child)
    {
        children.push_back(std::move(child));
    }

    virtual void destroy()
    {
        for (auto &child : children)
        {
            child->destroy();
        }
        children.clear();
        if (mesh)
        {
            if (mesh.use_count() == 1)
            {
                mesh->destroy();
            }
            mesh.reset();
        }
    }
};

template<typename T, typename... Args>
T *addObject(Object &parent, Args&&... args)
{
    auto obj = std::make_unique<T>(std::forward<Args>(args)...);
    T *ptr = obj.get();
    obj->pbrShader = parent.pbrShader;
    parent.addChild(std::move(obj));
    return ptr;
}
