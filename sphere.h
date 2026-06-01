#ifndef SPHERE_H
#define SPHERE_H

#include "object.h"

class Sphere : public Object {
public:
    Vec3 center;
    float radius;

    Sphere(const Vec3& c, float r, const Material& m)
        : Object(m), center(c), radius(r) {}

    bool intersect(const Ray& ray, float& t) const override;
    Vec3 getNormal(const Vec3& p) const override;
};

#endif
