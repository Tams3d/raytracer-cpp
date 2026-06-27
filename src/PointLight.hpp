#ifndef POINTLIGHT_HPP
#define POINTLIGHT_HPP

#include "BaseLight.hpp"

class PointLight : public BaseLight {
    public:
        PointLight();
        virtual ~PointLight() override;

        virtual bool computeIllumination(
            const Eigen::Vector3f &hitPoint, const Eigen::Vector3f &hitNormal,
            const std::vector<std::shared_ptr<BaseObject>> &objects,
            const std::shared_ptr<BaseObject> &currentObject,
            Eigen::Vector3f &outColour, float &outIntensity) override;
};

#endif
