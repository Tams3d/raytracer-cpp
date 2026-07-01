#include "PointLight.hpp"
#include <memory>
#include <vector>

PointLight::PointLight() : BaseLight() {
    colour = Eigen::Vector3f(255.0f, 255.0f, 255.0f);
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

    if (ndotL > 0.0f) {
        bool shadowed = false;
        Eigen::Vector3f startPoint = hitPoint + hitNormal * 0.0001f;
        Ray shadowRay(startPoint, startPoint + lightDir);

        Eigen::Vector3f shadowIntPoint;
        Eigen::Vector3f shadowLocalNormal;
        Eigen::Vector3f shadowLocalColour;

        for (const auto &obj : objects) {
            if (obj.get() != currentObject.get()) {
                if (obj->testIntersections(shadowRay, shadowIntPoint,
                                           shadowLocalNormal,
                                           shadowLocalColour)) {
                    shadowed = true;
                    break;
                }
            }
        }

        if (!shadowed) {
            outColour = colour;
            outIntensity = intensity * ndotL;
            return true;
        }
    }

    return false;
}
