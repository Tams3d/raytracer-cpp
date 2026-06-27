#include "Camera.hpp"
#include <Eigen/Core>
#include <Eigen/Geometry>

Camera::Camera() {
    position = Eigen::Vector3f(0.0f, 0.0f, 0.0f);
    lookAt = Eigen::Vector3f(0.0f, 0.0f, 0.0f);
    up = Eigen::Vector3f(0.0f, 1.0f, 0.0f);

    length = 1.0f;
    viewWidth = 2.0f;
    viewHeight = 2.0f;

    updateCameraGeometry();
}

void Camera::setPosition(const Eigen::Vector3f &pos) {
    position = pos;
    updateCameraGeometry();
}

void Camera::setLookAt(const Eigen::Vector3f &target) {
    lookAt = target;
    updateCameraGeometry();
}

void Camera::setUp(const Eigen::Vector3f &upVector) {
    up = upVector;
    updateCameraGeometry();
}

void Camera::setLength(float len) {
    length = len;
    updateCameraGeometry();
}

void Camera::setViewSize(float width, float height) {
    viewWidth = width;
    viewHeight = height;
    updateCameraGeometry();
}

const Eigen::Vector3f &Camera::getPosition() const {
    return position;
}

const Eigen::Vector3f &Camera::getLookAt() const {
    return lookAt;
}

const Eigen::Vector3f &Camera::getUp() const {
    return up;
}

Eigen::Vector3f Camera::getU() const {
    return screenU;
}

Eigen::Vector3f Camera::getV() const {
    return screenV;
}

Eigen::Vector3f Camera::getViewCenter() const {
    return screenCenter;
}

float Camera::getLength() const {
    return length;
}

float Camera::getViewWidth() const {
    return viewWidth;
}

float Camera::getViewHeight() const {
    return viewHeight;
}

void Camera::updateCameraGeometry() {
    forward = lookAt - position;
    forward.normalize();

    screenU = forward.cross(up);
    screenU.normalize();
    screenV = screenU.cross(forward);
    screenV.normalize();

    screenCenter = position + forward * length;

    screenU = screenU * viewWidth;
    screenV = screenV * viewHeight;
}

bool Camera::generateRay(float screenX, float screenY, Ray &cameraRay) const {
    Eigen::Vector3f pixelPosition =
        screenCenter + screenU * screenX + screenV * screenY;

    Eigen::Vector3f direction = (pixelPosition - position).normalized();
    cameraRay.origin = position;
    cameraRay.direction = direction;
    return true;
}
