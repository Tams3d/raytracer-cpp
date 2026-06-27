#ifndef SPHERE_HPP
#define SPHERE_HPP

#include "BaseObject.hpp"

class Sphere : public BaseObject {
    public:
        Sphere();

        virtual ~Sphere() override;

        virtual bool testIntersections(const Ray &castRay,
                                       Eigen::Vector3f &hitPoint,
                                       Eigen::Vector3f &hitNormal,
                                       Eigen::Vector3f &localColour) override;
};

#endif
