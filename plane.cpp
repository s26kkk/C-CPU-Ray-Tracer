#include "plane.h"
#include <cmath>

bool Plane::intersect(const Ray& ray, float& t) const {
    float denom = normal.dot(ray.direction);
    if (std::fabs(denom) < 1e-6f)
        return false;

    t = (point - ray.origin).dot(normal) / denom;
    return t > 0.001f;
}

Vec3 Plane::getNormal(const Vec3& p) const {
    return normal;
}

Vec3 Plane::getColor(const Vec3& p) const {
    if (!checkerboard)
        return material.color;

    int cx = (int)std::floor(p.x / checkerSize);
    int cz = (int)std::floor(p.z / checkerSize);

    if ((cx + cz) & 1)
        return altColor;

    return material.color;
}
