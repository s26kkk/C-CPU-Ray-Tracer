#ifndef OBJECT_H
#define OBJECT_H

#include "vec3.h"
#include "ray.h"
#include "material.h"

class Object {
public:
    Material material;

    Object(const Material& m) : material(m) {}
    virtual ~Object() = default;

    virtual bool intersect(const Ray& ray, float& t) const = 0;
    virtual Vec3 getNormal(const Vec3& p) const = 0;
    virtual Vec3 getColor(const Vec3& p) const {
        return material.color;
    }
};

#endif
