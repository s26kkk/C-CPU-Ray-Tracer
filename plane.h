#ifndef PLANE_H
#define PLANE_H

#include "object.h"
#include <cmath>

class Plane : public Object {
public:
    Vec3 point;
    Vec3 normal;
    bool checkerboard;
    Vec3 altColor;
    float checkerSize;

    Plane(const Vec3& p, const Vec3& n, const Material& m,
          bool checker = false,
          const Vec3& alt = Vec3(30, 30, 30),
          float size = 1.0f)
        : Object(m), point(p), normal(n.normalized()),
          checkerboard(checker), altColor(alt), checkerSize(size) {}

    bool intersect(const Ray& ray, float& t) const override;
    Vec3 getNormal(const Vec3& p) const override;
    Vec3 getColor(const Vec3& p) const override;
};

#endif
