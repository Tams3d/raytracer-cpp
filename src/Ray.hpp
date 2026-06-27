#ifndef RAY_HPP
#define RAY_HPP

#include <Eigen/Core>

class Ray {
    public:
        Ray();
        Ray(const Eigen::Vector3f &point1, const Eigen::Vector3f &point2);

        Eigen::Vector3f origin;
        Eigen::Vector3f direction;
};

#endif
