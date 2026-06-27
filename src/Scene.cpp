#include "Scene.hpp"

#include "BaseObject.hpp"
#include "PointLight.hpp"
#include "Sphere.hpp"

#include <Eigen/Core>

#include <algorithm>
#include <iostream>
#include <limits>
#include <memory>
#include <vector>

Scene::Scene() {
    camera.setPosition({0.0f, -10.0f, 0.0f});
    camera.setLookAt({0.0f, 0.0f, 0.0f});
    camera.setUp({0.0f, 0.0f, 1.0f});
    camera.setViewSize(0.25f, 0.25f * 9.0f / 16.0f);
    camera.updateCameraGeometry();

    objects.push_back(std::make_shared<Sphere>());

    auto pointLight = std::make_shared<PointLight>();
    pointLight->location = Eigen::Vector3f(-5.0f, -10.0f, 5.0f);
    lights.push_back(pointLight);
}

bool Scene::render(Image &outputImage) {
    int xSize = outputImage.getXSize();
    int ySize = outputImage.getYSize();

    float xFact = 1.0f / (static_cast<float>(xSize) / 2.0f);
    float yFact = 1.0f / (static_cast<float>(ySize) / 2.0f);

    float minDist = std::numeric_limits<float>::max();
    float maxDist = 0.0f;

    for (int x = 0; x < xSize; ++x) {
        for (int y = 0; y < ySize; ++y) {
            float normX = (static_cast<float>(x) * xFact) - 1.0f;
            float normY = 1.0f - (static_cast<float>(y) * yFact);

            Ray ray;
            camera.generateRay(normX, normY, ray);

            Eigen::Vector3f hitPoint;
            Eigen::Vector3f hitNormal;
            Eigen::Vector3f localColour;

            bool hit = false;

            for (const auto &object : objects) {
                if (object->testIntersections(ray, hitPoint, hitNormal,
                                              localColour)) {
                    hit = true;

                    float dist = (hitPoint - ray.origin).norm();
                    minDist = std::min(minDist, dist);
                    maxDist = std::max(maxDist, dist);

                    float intensity = 0.0f;
                    Eigen::Vector3f lightColour;
                    bool illuminated = false;

                    for (const auto &light : lights) {
                        illuminated = light->computeIllumination(
                            hitPoint, hitNormal, objects, object, lightColour,
                            intensity);
                    }

                    if (illuminated) {
                        outputImage.setPixel(x, y, localColour.x() * intensity,
                                             localColour.y() * intensity,
                                             localColour.z() * intensity);
                    } else {
                        outputImage.setPixel(x, y, 0.0f, 0.0f, 0.0f);
                    }
                }
            }

            if (!hit) {
                outputImage.setPixel(x, y, 0.0f, 0.0f, 0.0f);
            }
        }
    }

    std::cout << "Minimum distance: " << minDist
              << "  Maximum distance: " << maxDist << "\n";

    return true;
}
