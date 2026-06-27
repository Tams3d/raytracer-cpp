#include "Scene.hpp"
#include <Eigen/Core>
#include <iostream>

Scene::Scene() {
    camera.setPosition({0.0f, 0.0f, -2.0f});
    camera.setLookAt({0.0f, 0.0f, 0.0f});
    camera.setUp(Eigen::Vector3f(0.0f, 1.0f, 0.0f));
    camera.setViewSize(16.0f * 0.25f, 9.0f * 0.25f);
    camera.updateCameraGeometry();
}

bool Scene::render(Image &outputImage) {
    const int X_SIZE = outputImage.getXSize();
    const int Y_SIZE = outputImage.getYSize();

    const float X_FACT = 2.0f / static_cast<float>(X_SIZE);
    const float Y_FACT = 2.0f / static_cast<float>(Y_SIZE);

    float runningMin = 1e6f;
    float runningMax = 0.0f;

    float centerDist = camera.getPosition().norm();
    float minDist = centerDist - 1.0f;
    float maxDist = std::sqrt(centerDist * centerDist - 1.0f);

    for (int x = 0; x < X_SIZE; ++x) {
        for (int y = 0; y < Y_SIZE; ++y) {
            float normX = (static_cast<float>(x) * X_FACT) - 1.0f;
            float normY = (static_cast<float>(y) * Y_FACT) - 1.0f;

            Ray cameraRay;
            camera.generateRay(normX, normY, cameraRay);

            Eigen::Vector3f intersectionPoint;
            Eigen::Vector3f localNormal;
            Eigen::Vector3f localColour;

            bool validInt = testSphere.testIntersections(
                cameraRay, intersectionPoint, localNormal, localColour);

            if (validInt) {
                float dist = (intersectionPoint - cameraRay.origin).norm();
                if (dist > runningMax)
                    runningMax = dist;
                if (dist < runningMin)
                    runningMin = dist;

                float tShade = (dist - minDist) / (maxDist - minDist);
                if (tShade < 0.0f)
                    tShade = 0.0f;
                if (tShade > 1.0f)
                    tShade = 1.0f;

                float shade = 1.0f - tShade;

                outputImage.setPixel(x, y, localColour.x() * shade,
                                     localColour.y(),
                                     localColour.z());
            } else {
                outputImage.setPixel(x, y, 0.0f, 0.0f, 0.0f);
            }
        }
    }

    std::cout << "minDist: " << runningMin << "  maxDist: " << runningMax << "\n" << std::flush;

    return true;
}
