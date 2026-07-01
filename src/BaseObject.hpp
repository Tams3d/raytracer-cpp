#ifndef BASEOBJECT_HPP
#define BASEOBJECT_HPP

#include "GTform.hpp"
#include "Ray.hpp"
#include <Eigen/Core>
#include <cmath>

class BaseObject {
    public:
        BaseObject();
        virtual ~BaseObject();

        void setTransform(const GTform &transform);

        virtual bool testIntersections(const Ray &castRay,
                                       Eigen::Vector3f &hitPoint,
                                       Eigen::Vector3f &hitNormal,
                                       Eigen::Vector3f &localColour);

        template <typename T>
        bool isClose(T a, T b, T rel_tol = 1e-05f, T abs_tol = 1e-08f) {
            return std::abs(a - b) <=
                   std::max(rel_tol * std::max(std::abs(a), std::abs(b)),
                            abs_tol);
        }

        Eigen::Vector3f basecolor[3];
        GTform transform;
};

#endif
