#include "Sphere.hpp"
#include <Eigen/Core>

Sphere::Sphere() {}

Sphere::~Sphere() {}

bool Sphere::testIntersections(const Ray &castRay, Eigen::Vector3f &hitPoint,
                               Eigen::Vector3f &hitNormal,
                               Eigen::Vector3f &localColour) {
    Eigen::Vector3f vhat = castRay.direction.normalized();

    float b = 2.0f * castRay.origin.dot(vhat);
    float c = castRay.origin.dot(castRay.origin) - 1.0f;

    float discriminant = b * b - 4.0f * c;

    if (discriminant < 0.0f)
        return false;

    float sqrtD = std::sqrt(discriminant);
    float t1 = (-b - sqrtD) / 2.0f;
    float t2 = (-b + sqrtD) / 2.0f;

    if ((t1 < 0.0f) || (t2 < 0.0f))
        return false;

    float t = (t1 < t2) ? t1 : t2;

    hitPoint = castRay.origin + t * vhat;
    hitNormal = hitPoint;
    hitNormal.normalize();
    localColour = Eigen::Vector3f(1.0f, 0.0f, 0.0f);

    return true;
}
