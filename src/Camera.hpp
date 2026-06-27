#ifndef CAMERA_HPP
#define CAMERA_HPP

#include "Ray.hpp"
#include <Eigen/Core>

class Camera {
    public:
        Camera();

        void setPosition(const Eigen::Vector3f &pos);
        void setLookAt(const Eigen::Vector3f &target);
        void setUp(const Eigen::Vector3f &upVector);
        void setLength(float len);
        void setViewSize(float width, float height);

        const Eigen::Vector3f &getPosition() const;
        const Eigen::Vector3f &getLookAt() const;
        const Eigen::Vector3f &getUp() const;

        Eigen::Vector3f getU() const;
        Eigen::Vector3f getV() const;
        Eigen::Vector3f getViewCenter() const;

        float getLength() const;
        float getViewWidth() const;
        float getViewHeight() const;

        bool generateRay(float screenX, float screenY, Ray &cameraRay) const;
        void updateCameraGeometry();

    private:
        Eigen::Vector3f position;
        Eigen::Vector3f lookAt;
        Eigen::Vector3f up;

        float length;
        float viewWidth;
        float viewHeight;

        Eigen::Vector3f alignmentVector;
        Eigen::Vector3f projectionScreenU;
        Eigen::Vector3f projectionScreenV;
        Eigen::Vector3f projectionScreenCenter;
};

#endif
