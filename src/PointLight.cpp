#include "PointLight.hpp"
#include <cmath>

PointLight::PointLight() : BaseLight() {
    colour = Eigen::Vector3f(1.0f, 1.0f, 1.0f);
    intensity = 1.0f;
}

PointLight::~PointLight() {}

bool PointLight::computeIllumination(
    const Eigen::Vector3f &hitPoint, const Eigen::Vector3f &hitNormal,
    const std::vector<std::shared_ptr<BaseObject>> &objects,
    const std::shared_ptr<BaseObject> &currentObject,
    Eigen::Vector3f &outColour, float &outIntensity) {
    Eigen::Vector3f lightDir = (location - hitPoint).normalized();

    float ndotL = hitNormal.dot(lightDir);
    ndotL = std::clamp(ndotL, 0.0f, 1.0f);

    float angle = std::acos(ndotL);

    if (angle > 1.5708f) {
        outColour = colour;
        outIntensity = 0.0f;
        return false;
    }

    outColour = colour;
    outIntensity = intensity * (1.0f - (angle / 1.5708f));

    return true;
}