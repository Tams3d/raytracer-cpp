#include "BaseObject.hpp"

BaseObject::BaseObject() {}

BaseObject::~BaseObject() {}

void BaseObject::setTransform(const GTform &newTransform) {
    transform = newTransform;
}

bool BaseObject::testIntersections(const Ray &castRay,
                                   Eigen::Vector3f &hitPoint,
                                   Eigen::Vector3f &hitNormal,
                                   Eigen::Vector3f &localColour) {
    return false;
}
