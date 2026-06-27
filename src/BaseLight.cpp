#include "BaseLight.hpp"

BaseLight::BaseLight() = default;

bool BaseLight::computeIllumination(
    const Eigen::Vector3f &hitPoint, const Eigen::Vector3f &hitNormal,
    const std::vector<std::shared_ptr<BaseObject>> &objects,
    const std::shared_ptr<BaseObject> &currentObject,
    Eigen::Vector3f &outColour, float &outIntensity) {
    return false;
}