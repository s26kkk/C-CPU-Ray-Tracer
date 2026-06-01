#include "sphere.h"
#include <cmath>

bool Sphere::intersect(const Ray& ray, float& t) const {
    Vec3 oc = ray.origin - center;
    float a = ray.direction.dot(ray.direction);
    float b = 2.0f * oc.dot(ray.direction);
    float c = oc.dot(oc) - radius * radius;
    float discriminant = b * b - 4.0f * a * c;

    if (discriminant < 0.0f)
        return false;

    float sqrtD = std::sqrt(discriminant);
    float t0 = (-b - sqrtD) / (2.0f * a);
    float t1 = (-b + sqrtD) / (2.0f * a);
    const float EPS = 0.001f;

    if (t0 > EPS && t1 > EPS)
        t = (t0 < t1) ? t0 : t1;
    else if (t0 > EPS)
        t = t0;
    else if (t1 > EPS)
        t = t1;
    else
        return false;

    return true;
}

Vec3 Sphere::getNormal(const Vec3& p) const {
    return (p - center).normalized();
}
