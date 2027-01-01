#ifndef CAMERA_H
#define CAMERA_H

#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <array>
#include "models/position.h"
#include "external/glm/glm.hpp"
#include "external/glm/gtc/matrix_transform.hpp"

struct CameraUniform {

};

class Camera {
private:
    glm::vec3 target = glm::vec3(0.0f, 0.0f, 3.0f);
    float x, y;
    float yaw = 0.0f;
    float pitch = 0.0f;
    float distance = 300.0f;

public:
    inline glm::vec3 getPosition() const { 
        return target + distance * glm::vec3(
            cosf(pitch) * sinf(yaw),
            sinf(pitch),
            cosf(pitch) * cosf(yaw));
     }

     inline Camera() {
        x;
        y;
        target   = glm::vec3(x, y, 0.0f);
     }

    inline void rotate(float dyaw, float dpitch) {
        yaw += dyaw;
        pitch = glm::clamp(pitch + dpitch, glm::radians(-89.0f), glm::radians(89.0f));
    }
    inline void zoom(float amount) {
        distance = glm::clamp(distance + amount, 0.5f, 50.0f);
    }
    inline void move(float sx, float sy) {
        x += sx;
        y += sy;
        target = glm::vec3(x, y, 0.0f);
    }

    // Get the view for le vertexes to be in the right spots
    inline glm::mat4 getViewProjWindow(SDL_Window *window) const {
        int w, h;
        SDL_GetWindowSizeInPixels(window, &w, &h);
        return getViewProj(static_cast<float>(w) / static_cast<float>(h));
    }

    inline glm::mat4 getViewProj(float aspect) const {
        glm::mat4 view = glm::lookAt(getPosition(), target, glm::vec3(0, 0, 0));
        glm::mat4 proj = glm::perspectiveRH_ZO(glm::radians(45.0f), aspect, 0.1f, 100.0f);
        return proj * view;
    }
};

#endif