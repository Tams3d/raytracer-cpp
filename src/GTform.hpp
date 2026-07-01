#ifndef GTFORM_HPP
#define GTFORM_HPP

#include "Ray.hpp"
#include <Eigen/Core>
#include <cstdint>

enum class TransformDirection : std::uint8_t { Forward, Backward };

class GTform {
    public:
        GTform() noexcept;
        GTform(const Eigen::Matrix4f &forward, const Eigen::Matrix4f &backward) noexcept;
        GTform(const Eigen::Vector3f &translation,
               const Eigen::Vector3f &rotation,
               const Eigen::Vector3f &scale) noexcept;

        GTform(const GTform &) = default;
        GTform(GTform &&) = default;
        ~GTform() = default;

        void setTransform(const Eigen::Vector3f &translation,
                          const Eigen::Vector3f &rotation,
                          const Eigen::Vector3f &scale) noexcept;

        const Eigen::Matrix4f &getForward() const noexcept;
        const Eigen::Matrix4f &getBackward() const noexcept;

        Eigen::Vector3f transform(const Eigen::Vector3f &vector,
                                   TransformDirection direction) const;
        Eigen::Matrix4f transform(const Eigen::Matrix4f &matrix,
                                  TransformDirection direction) const;
        Ray transform(const Ray &ray, TransformDirection direction) const;

        Eigen::Vector3f applyNormal(const Eigen::Vector3f &normal) const noexcept;

        GTform &operator=(const GTform &rhs) noexcept;
        friend GTform operator*(const GTform &lhs, const GTform &rhs) noexcept;

    private:
        void updateNormalMatrix() noexcept;

        Eigen::Matrix4f forwardTransform = Eigen::Matrix4f::Identity();
        Eigen::Matrix4f backwardTransform = Eigen::Matrix4f::Identity();
        Eigen::Matrix3f normalMatrix = Eigen::Matrix3f::Identity();
};

#endif
