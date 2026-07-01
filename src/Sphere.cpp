#include "Sphere.hpp"
#include <Eigen/Core>

Sphere::Sphere() {}

Sphere::~Sphere() {}

bool Sphere::testIntersections(const Ray &castRay, Eigen::Vector3f &hitPoint,
                               Eigen::Vector3f &hitNormal,
                               Eigen::Vector3f &localColour) {
    Ray localRay = transform.transform(castRay, TransformDirection::Backward);

    Eigen::Vector3f vhat = localRay.direction.normalized();

    float b = 2.0f * localRay.origin.dot(vhat);
    float c = localRay.origin.dot(localRay.origin) - 1.0f;

    float discriminant = b * b - 4.0f * c;

    if (discriminant < 0.0f)
        return false;

    float sqrtD = std::sqrt(discriminant);
    float t1 = (-b - sqrtD) / 2.0f;
    float t2 = (-b + sqrtD) / 2.0f;

    if ((t1 < 0.0f) || (t2 < 0.0f))
        return false;

    float t = (t1 < t2) ? t1 : t2;

    Eigen::Vector3f localHitPoint = localRay.origin + t * vhat;

    hitPoint = transform.transform(localHitPoint, TransformDirection::Forward);

    hitNormal = transform.applyNormal(localHitPoint);
    hitNormal.normalize();

    localColour = basecolor[0];

    return true;
}
