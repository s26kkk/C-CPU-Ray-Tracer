#ifndef MATERIAL_H
#define MATERIAL_H

#include "vec3.h"

enum MaterialType {
    DIFFUSE,
    METAL,
    GLASS,
    EMISSIVE
};

struct Material {
    Vec3 color;
    float reflection;
    float refraction;
    float ior;
    MaterialType type;

    Material()
        : color(1, 1, 1), reflection(0), refraction(0), ior(1.0f), type(DIFFUSE) {}

    Material(Vec3 c, float r, float t, float i, MaterialType m = DIFFUSE)
        : color(c), reflection(r), refraction(t), ior(i), type(m) {}
};

#endif
