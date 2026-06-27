#ifndef SPHEREOBJ_HPP
#define SPHEREOBJ_HPP

#include "BaseObject.hpp"

class SphereObj : public BaseObject {
    public:
        SphereObj();

        virtual ~SphereObj() override;

        virtual bool testIntersections(const Ray &castRay,
                                       Eigen::Vector3f &intersectionPoint,
                                       Eigen::Vector3f &localNormal,
                                       Eigen::Vector3f &localColour) override;

    private:
};

#endif
