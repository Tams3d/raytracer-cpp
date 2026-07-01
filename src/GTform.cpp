#include "GTform.hpp"
#include <Eigen/LU>
#include <cmath>

GTform::GTform() noexcept {
    updateNormalMatrix();
}

GTform::GTform(const Eigen::Matrix4f &forward,
               const Eigen::Matrix4f &backward) noexcept
    : forwardTransform(forward), backwardTransform(backward) {
    updateNormalMatrix();
}

GTform::GTform(const Eigen::Vector3f &translation,
               const Eigen::Vector3f &rotation,
               const Eigen::Vector3f &scale) noexcept {
    setTransform(translation, rotation, scale);
}

void GTform::setTransform(const Eigen::Vector3f &translation,
                          const Eigen::Vector3f &rotation,
                          const Eigen::Vector3f &scale) noexcept {
    Eigen::Matrix4f translationMatrix = Eigen::Matrix4f::Identity();
    Eigen::Matrix4f rotationMatrixX   = Eigen::Matrix4f::Identity();
    Eigen::Matrix4f rotationMatrixY   = Eigen::Matrix4f::Identity();
    Eigen::Matrix4f rotationMatrixZ   = Eigen::Matrix4f::Identity();
    Eigen::Matrix4f scaleMatrix       = Eigen::Matrix4f::Identity();

    translationMatrix(0, 3) = translation.x();
    translationMatrix(1, 3) = translation.y();
    translationMatrix(2, 3) = translation.z();

    float cosX = std::cos(rotation.x());
    float sinX = std::sin(rotation.x());
    rotationMatrixX(1, 1) =  cosX;
    rotationMatrixX(1, 2) = -sinX;
    rotationMatrixX(2, 1) =  sinX;
    rotationMatrixX(2, 2) =  cosX;

    float cosY = std::cos(rotation.y());
    float sinY = std::sin(rotation.y());
    rotationMatrixY(0, 0) =  cosY;
    rotationMatrixY(0, 2) =  sinY;
    rotationMatrixY(2, 0) = -sinY;
    rotationMatrixY(2, 2) =  cosY;

    float cosZ = std::cos(rotation.z());
    float sinZ = std::sin(rotation.z());
    rotationMatrixZ(0, 0) =  cosZ;
    rotationMatrixZ(0, 1) = -sinZ;
    rotationMatrixZ(1, 0) =  sinZ;
    rotationMatrixZ(1, 1) =  cosZ;

    scaleMatrix(0, 0) = scale.x();
    scaleMatrix(1, 1) = scale.y();
    scaleMatrix(2, 2) = scale.z();

    forwardTransform = translationMatrix *
                       scaleMatrix *
                       rotationMatrixX *
                       rotationMatrixY *
                       rotationMatrixZ;

    backwardTransform = forwardTransform.inverse();
    updateNormalMatrix();
}

const Eigen::Matrix4f &GTform::getForward() const noexcept {
    return forwardTransform;
}

const Eigen::Matrix4f &GTform::getBackward() const noexcept {
    return backwardTransform;
}

Eigen::Vector3f GTform::transform(const Eigen::Vector3f &vector,
                                   TransformDirection direction) const {
    Eigen::Vector4f temp(vector.x(), vector.y(), vector.z(), 1.0f);
    if (direction == TransformDirection::Forward)
        temp = forwardTransform * temp;
    else
        temp = backwardTransform * temp;
    return temp.head<3>();
}

Eigen::Matrix4f GTform::transform(const Eigen::Matrix4f &matrix,
                                  TransformDirection direction) const {
    if (direction == TransformDirection::Forward)
        return forwardTransform * matrix;
    return backwardTransform * matrix;
}

Ray GTform::transform(const Ray &ray,
                      TransformDirection direction) const {
    Eigen::Vector4f origin(ray.origin.x(), ray.origin.y(),
                           ray.origin.z(), 1.0f);
    Eigen::Vector4f dir(ray.direction.x(), ray.direction.y(),
                        ray.direction.z(), 0.0f);

    Eigen::Vector4f outOrigin;
    Eigen::Vector4f outDirection;

    if (direction == TransformDirection::Forward) {
        outOrigin    = forwardTransform  * origin;
        outDirection = forwardTransform  * dir;
    } else {
        outOrigin    = backwardTransform * origin;
        outDirection = backwardTransform * dir;
    }

    return Ray(outOrigin.head<3>(), outOrigin.head<3>() + outDirection.head<3>().normalized());
}

Eigen::Vector3f GTform::applyNormal(const Eigen::Vector3f &normal) const noexcept {
    return normalMatrix * normal;
}

GTform &GTform::operator=(const GTform &rhs) noexcept {
    if (this != &rhs) {
        forwardTransform  = rhs.forwardTransform;
        backwardTransform = rhs.backwardTransform;
        normalMatrix      = rhs.normalMatrix;
    }
    return *this;
}

GTform operator*(const GTform &lhs, const GTform &rhs) noexcept {
    GTform result;
    result.forwardTransform  = lhs.forwardTransform  * rhs.forwardTransform;
    result.backwardTransform = rhs.backwardTransform * lhs.backwardTransform;
    result.updateNormalMatrix();
    return result;
}

void GTform::updateNormalMatrix() noexcept {
    normalMatrix = forwardTransform.topLeftCorner<3, 3>();
    normalMatrix = normalMatrix.inverse().transpose();
}
