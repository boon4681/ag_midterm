#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Libs/Window.h"
#include "Keyboard.h"
#include "Resource.h"
#include "Camera.h"
#include "Scene.h"

const GLint WIDTH = 1280, HEIGHT = 720;

int main()
{
    Window window(WIDTH, HEIGHT, 3, 3);
    if (window.initialise() != 0)
        return -1;

    GLFWwindow *w = window.getWindow();
    glfwSetWindowTitle(w, "ACG Midterm");
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    PBRShader pbr;
    pbr.init();

    Scene scene;
    scene.init(&pbr);

    Camera camera(glm::vec3(0.0f, 0.0f, 15.0f));
    glm::mat4 proj = glm::perspective(glm::radians(45.0f), float(WIDTH) / float(HEIGHT), 0.1f, 100.0f);
    glClearColor(0.1804f, 0.1804f, 0.1804f, 1.0f);

    float lastTime = static_cast<float>(glfwGetTime());

    while (!glfwWindowShouldClose(w))
    {
        float now = static_cast<float>(glfwGetTime());
        float dt = now - lastTime;
        lastTime = now;

        glfwPollEvents();

        if (Keyboard::pressedOnce(w, GLFW_KEY_ESCAPE))
        {
            glfwSetWindowShouldClose(w, GLFW_TRUE);
        }

        camera.update(w, dt);
        scene.update(dt, w);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 view = camera.getTransformMatrix();
        glm::vec3 camPos = camera.getPosition();

        pbr.UseShader();
        glUniformMatrix4fv(pbr.uView, 1, GL_FALSE, &view[0][0]);
        glUniformMatrix4fv(pbr.uProj, 1, GL_FALSE, &proj[0][0]);
        glUniform3f(pbr.uCamPos, camPos.x, camPos.y, camPos.z);

        scene.draw();

        glfwSwapBuffers(w);
    }

    scene.destroy();
    return 0;
}
