#include "BaseObject.hpp"

BaseObject::BaseObject() {}

BaseObject::~BaseObject() {}

bool BaseObject::testIntersections(const Ray &castRay,
                                   Eigen::Vector3f &intersectionPoint,
                                   Eigen::Vector3f &localNormal,
                                   Eigen::Vector3f &localColour) {
    return false;
}
