#pragma once
#include <cmath>
#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Keyboard.h"

class Camera
{
public:
    Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 15.0f), float yaw = -90.0f, float pitch = 0.0f);

    void update(GLFWwindow *win, float dt);

    glm::mat4 getTransformMatrix() const;
    glm::vec3 getPosition() const { return position; }
    glm::vec3 position;
    float yaw;
    float pitch;

    glm::vec3 front;
    glm::vec3 right;
    glm::vec3 up;

    bool rightMouseDown;
    bool middleMouseDown;
    double lastMouseX;
    double lastMouseY;

    float moveSpeed;
    float lookSensitivity;
    float panSensitivity;
    float scrollSpeed;

    void updateVectors();
};

inline Camera::Camera(glm::vec3 position, float yaw, float pitch) :
    position(position),
    yaw(yaw),
    pitch(pitch),
    rightMouseDown(false),
    middleMouseDown(false),
    lastMouseX(0.0),
    lastMouseY(0.0),
    moveSpeed(10.0f),
    lookSensitivity(0.15f),
    panSensitivity(0.02f),
    scrollSpeed(2.0f)
{
    updateVectors();
}

void Camera::update(GLFWwindow *win, float dt)
{
    rightMouseDown = glfwGetMouseButton(win, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS;
    middleMouseDown = glfwGetMouseButton(win, GLFW_MOUSE_BUTTON_MIDDLE) == GLFW_PRESS;

    double mx, my;
    glfwGetCursorPos(win, &mx, &my);
    double dx = mx - lastMouseX;
    double dy = my - lastMouseY;
    lastMouseX = mx;
    lastMouseY = my;

    if (rightMouseDown)
    {
        yaw += static_cast<float>(dx) * lookSensitivity;
        pitch -= static_cast<float>(dy) * lookSensitivity;
        if (pitch > 89.0f) pitch = 89.0f;
        if (pitch < -89.0f) pitch = -89.0f;
        updateVectors();

        float speed = moveSpeed * dt;
        if (glfwGetKey(win, GLFW_KEY_W) == GLFW_PRESS)          position += front * speed;
        if (glfwGetKey(win, GLFW_KEY_S) == GLFW_PRESS)          position -= front * speed;
        if (glfwGetKey(win, GLFW_KEY_A) == GLFW_PRESS)          position -= right * speed;
        if (glfwGetKey(win, GLFW_KEY_D) == GLFW_PRESS)          position += right * speed;
        if (glfwGetKey(win, GLFW_KEY_SPACE) == GLFW_PRESS)      position += glm::vec3(0, 1, 0) * speed;
        if (glfwGetKey(win, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) position -= glm::vec3(0, 1, 0) * speed;
    }

    if (middleMouseDown)
    {
        position -= right * static_cast<float>(dx) * panSensitivity;
        position += up * static_cast<float>(dy) * panSensitivity;
    }

    if (Keyboard::pressedOnce(win, GLFW_KEY_LEFT_ALT) || Keyboard::pressedOnce(win, GLFW_KEY_RIGHT_ALT))
    {
        std::cout
            << "Camera Info\n"
            << "Position: (" << position.x << ", " << position.y << ", " << position.z << ")\n"
            << "Yaw: " << yaw << ", Pitch: " << pitch << "\n"
            << "Front: (" << front.x << ", " << front.y << ", " << front.z << ")\n"
            << "Right: (" << right.x << ", " << right.y << ", " << right.z << ")\n"
            << "Up: (" << up.x << ", " << up.y << ", " << up.z << ")\n"
            << "\n"
            ;
    }
}

glm::mat4 Camera::getTransformMatrix() const
{
    return glm::lookAt(position, position + front, glm::vec3(0, 1, 0));
}

void Camera::updateVectors()
{
    front.x = std::cos(glm::radians(pitch)) * std::cos(glm::radians(yaw));
    front.y = std::sin(glm::radians(pitch));
    front.z = std::cos(glm::radians(pitch)) * std::sin(glm::radians(yaw));
    front = glm::normalize(front);
    right = glm::normalize(glm::cross(front, glm::vec3(0, 1, 0)));
    up = glm::normalize(glm::cross(right, front));
}

