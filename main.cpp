#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <chrono>
#include <cstdlib>

#include "vec3.h"
#include "ray.h"
#include "sphere.h"
#include "plane.h"
#include "material.h"
#include "object.h"
#include "scene.h"

constexpr float PI = 3.1415926535f;
constexpr float EPSILON = 0.01f;
constexpr int MAX_DEPTH = 5;

Vec3 reflect(const Vec3& I, const Vec3& N) {
    return I - N * (2.0f * I.dot(N));
}

Vec3 refract(const Vec3& I, const Vec3& N, float ior) {
    float cosi = std::clamp(I.dot(N), -1.0f, 1.0f);
    float etai = 1.0f;
    float etat = ior;
    Vec3 n = N;

    if (cosi > 0) {
        std::swap(etai, etat);
        n = N * -1;
    } else {
        cosi = -cosi;
    }

    float eta = etai / etat;
    float k = 1 - eta * eta * (1 - cosi * cosi);

    if (k < 0)
        return I;

    return I * eta + n * (eta * cosi - std::sqrt(k));
}

float fresnel(const Vec3& I, const Vec3& N, float ior) {
    float cosi = std::clamp(I.dot(N), -1.0f, 1.0f);
    float etai = 1.0f, etat = ior;

    if (cosi > 0)
        std::swap(etai, etat);

    float sint = etai / etat * std::sqrt(std::max(0.0f, 1 - cosi * cosi));

    if (sint >= 1.0f)
        return 1.0f;

    float cost = std::sqrt(std::max(0.0f, 1 - sint * sint));
    cosi = std::fabs(cosi);

    float Rs = (etat * cosi - etai * cost) / (etat * cosi + etai * cost);
    float Rp = (etai * cosi - etat * cost) / (etai * cosi + etat * cost);

    return (Rs * Rs + Rp * Rp) * 0.5f;
}

int clamp255(float v) {
    return (int)std::max(0.0f, std::min(255.0f, v));
}

Vec3 trace(const Ray& ray,
           const std::vector<Object*>& objects,
           const Vec3& lightPos,
           float lightRadius,
           int depth) {

    if (depth > MAX_DEPTH)
        return Vec3(0, 0, 0);

    Object* hitObject = nullptr;
    float closestT = 1e9f;

    for (Object* obj : objects) {
        float t;
        if (obj->intersect(ray, t)) {
            if (t < closestT) {
                closestT = t;
                hitObject = obj;
            }
        }
    }

    if (!hitObject) {
        Vec3 d = ray.direction.normalized();
        float t = 0.5f * (d.y + 1.0f);
        return Vec3(20, 30, 60) * (1 - t) + Vec3(120, 160, 255) * t;
    }

    Vec3 hitPoint = ray.origin + ray.direction * closestT;
    Vec3 normal = hitObject->getNormal(hitPoint);
    Vec3 baseColor = hitObject->getColor(hitPoint);

    if (hitObject->material.type == EMISSIVE)
        return hitObject->material.color;

    Vec3 lightDir = (lightPos - hitPoint).normalized();
    float distToLight = (lightPos - hitPoint).length();

    int shadowSamples = 12;
    float shadow = 0.0f;

    for (int i = 0; i < shadowSamples; i++) {
        Vec3 offset(
            ((float)rand() / RAND_MAX - 0.5f) * lightRadius,
            ((float)rand() / RAND_MAX - 0.5f) * lightRadius,
            ((float)rand() / RAND_MAX - 0.5f) * lightRadius
        );

        Vec3 sampleLight = lightPos + offset;
        Vec3 toLight = (sampleLight - hitPoint).normalized();
        Ray shadowRay(hitPoint + normal * EPSILON, toLight);

        bool blocked = false;

        for (Object* obj : objects) {
            float t;
            if (obj != hitObject && obj->intersect(shadowRay, t)) {
                if (t < distToLight) {
                    blocked = true;
                    break;
                }
            }
        }

        if (!blocked)
            shadow += 1.0f;
    }

    shadow /= shadowSamples;

    float diffuse = std::max(0.0f, normal.dot(lightDir));
    float light = 0.15f + shadow * 0.85f * diffuse;
    Vec3 localColor = baseColor * light;

    float kr = hitObject->material.reflection;
    Vec3 reflected(0, 0, 0);

    if (kr > 0) {
        Vec3 rdir = reflect(ray.direction, normal).normalized();
        Ray r(hitPoint + normal * EPSILON, rdir);
        reflected = trace(r, objects, lightPos, lightRadius, depth + 1);
    }

    float kt = hitObject->material.refraction;
    Vec3 refracted(0, 0, 0);

    if (kt > 0) {
        Vec3 rdir = refract(ray.direction, normal, hitObject->material.ior).normalized();
        Ray r(hitPoint - normal * EPSILON, rdir);
        refracted = trace(r, objects, lightPos, lightRadius, depth + 1);
    }

    float f = (kt > 0) ? fresnel(ray.direction, normal, hitObject->material.ior) : 0.0f;
    float kr_final = kr + (1.0f - kr) * f;
    float kt_final = kt * (1.0f - f);

    return localColor * (1.0f - kr_final - kt_final)
         + reflected * kr_final
         + refracted * kt_final;
}

int main(int argc, char* argv[]) {
    auto start = std::chrono::high_resolution_clock::now();
    SceneSettings scene = getDefaultScene();

    int width = 1200;
    int height = 600;

    if (argc >= 3) {
        width = std::atoi(argv[1]);
        height = std::atoi(argv[2]);
    }

    std::ofstream file("image.ppm");
    file << "P3\n" << width << " " << height << "\n255\n";

    // materials
    Material floorMat(Vec3(220, 220, 220), 0.05f, 0.0f, 1.0f, DIFFUSE);
    Material redMat(Vec3(220, 70, 70), 0.05f, 0.0f, 1.0f, DIFFUSE);
    Material blueMat(Vec3(70, 140, 230), 0.10f, 0.0f, 1.0f, DIFFUSE);
    Material mirrorMat(Vec3(240, 240, 240), 0.95f, 0.0f, 1.0f, METAL);
    Material glass(Vec3(200, 255, 255), 0.05f, 0.95f, 1.5f, GLASS);

    // scene objects
    Plane floor(Vec3(0, -1, 0), Vec3(0, 1, 0),
                floorMat, true, Vec3(35, 35, 35), 1.0f);
    Sphere s1(Vec3(-1.8f, -0.1f, -5.0f), 0.9f, redMat);
    Sphere s2(Vec3(0.0f, -0.25f, -4.2f), 0.65f, blueMat);
    Sphere s3(Vec3(2.0f, 0.0f, -6.0f), 1.15f, mirrorMat);
    Sphere glassSphere(Vec3(0.3f, 0.6f, -3.2f), 0.75f, glass);

    std::vector<Object*> objects = { &floor, &s1, &s2, &s3, &glassSphere };

    float scale = std::tan(scene.fov * 0.5f * PI / 180.0f);
    float aspect = float(width) / float(height);

    // render image
    for (int j = 0; j < height; ++j) {
        for (int i = 0; i < width; ++i) {
            float x = (2.0f * (i + 0.5f) / width - 1.0f);
            float y = (1.0f - 2.0f * (j + 0.5f) / height);

            Vec3 dir(
                x * aspect * scale,
                y * scale,
                -1.0f
            );

            Ray ray(scene.cameraPos, dir.normalized());
            Vec3 color = trace(ray, objects, scene.lightPos, scene.lightRadius, 0);

            file << clamp255(color.x) << " "
                 << clamp255(color.y) << " "
                 << clamp255(color.z) << "\n";
        }
    }

    file.close();

    auto end = std::chrono::high_resolution_clock::now();
    float sec = std::chrono::duration<float>(end - start).count();
    std::cout << "Rendered in " << sec << "s\n";

    return 0;
}