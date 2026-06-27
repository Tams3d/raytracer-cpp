#include "Ray.hpp"

Ray::Ray() {
    origin = Eigen::Vector3f(0.0f, 0.0f, 0.0f);
    direction = Eigen::Vector3f(0.0f, 0.0f, 1.0f);
}

Ray::Ray(const Eigen::Vector3f &point1, const Eigen::Vector3f &point2) {
    origin = point1;
    direction = point2 - point1;
}
