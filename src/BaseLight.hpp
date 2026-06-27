#ifndef BASELIGHT_HPP
#define BASELIGHT_HPP

#include "BaseObject.hpp"
#include "Ray.hpp"
#include <Eigen/Core>
#include <memory>
#include <vector>

class BaseLight {
    public:
        BaseLight();
        virtual ~BaseLight() = default;

        virtual bool computeIllumination(
            const Eigen::Vector3f &hitPoint, const Eigen::Vector3f &hitNormal,
            const std::vector<std::shared_ptr<BaseObject>> &objects,
            const std::shared_ptr<BaseObject> &currentObject,
            Eigen::Vector3f &outColour, float &outIntensity);

        Eigen::Vector3f colour;
        Eigen::Vector3f location;
        float intensity;
};
#endif