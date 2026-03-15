#pragma once

#include <cmath>
#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Keyboard
{
public:
    static bool pressedOnce(GLFWwindow *win, int key)
    {
        int  cur = glfwGetKey(win, key);
        bool fired = (cur == GLFW_PRESS && prev[key] != GLFW_PRESS);
        prev[key] = cur;
        return fired;
    }
private:
    inline static int prev[GLFW_KEY_LAST + 1] = {};
};
