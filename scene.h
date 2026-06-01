#ifndef SCENE_H
#define SCENE_H

#include "vec3.h"

struct SceneSettings {
    Vec3 cameraPos;
    Vec3 lightPos;
    float lightRadius;
    float fov;
};

inline SceneSettings getDefaultScene() {
    SceneSettings s;
    s.cameraPos = Vec3(0, 1.2f, 3.0f);
    s.lightPos = Vec3(6, 8, 2);
    s.lightRadius = 1.2f;
    s.fov = 90.0f;
    return s;
}

#endif
