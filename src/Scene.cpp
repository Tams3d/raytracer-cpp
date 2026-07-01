#include "Scene.hpp"

#include "GTform.hpp"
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
    camera.setViewSize(0.25f, 0.140625f);
    camera.updateCameraGeometry();

    auto sphere1 = std::make_shared<Sphere>();
    sphere1->setTransform(GTform(Eigen::Vector3f(-1.5f, 0.0f, 0.0f),
                                 Eigen::Vector3f(0.0f, 0.0f, 0.0f),
                                 Eigen::Vector3f(0.5f, 0.5f, 0.75f)));
    sphere1->basecolor[0] = Eigen::Vector3f(1.0f, 0.0f, 0.0f);
    objects.push_back(sphere1);

    auto sphere2 = std::make_shared<Sphere>();
    sphere2->setTransform(GTform(Eigen::Vector3f(0.0f, 0.0f, 0.0f),
                                 Eigen::Vector3f(0.0f, 0.0f, 0.0f),
                                 Eigen::Vector3f(0.75f, 0.5f, 0.5f)));
    sphere2->basecolor[0] = Eigen::Vector3f(0.0f, 1.0f, 0.0f);
    objects.push_back(sphere2);

    auto sphere3 = std::make_shared<Sphere>();
    sphere3->setTransform(GTform(Eigen::Vector3f(1.5f, 0.0f, 0.0f),
                                 Eigen::Vector3f(0.0f, 0.0f, 0.0f),
                                 Eigen::Vector3f(0.75f, 0.75f, 0.75f)));
    sphere3->basecolor[0] = Eigen::Vector3f(0.0f, 0.0f, 1.0f);
    objects.push_back(sphere3);

    auto pointLight = std::make_shared<PointLight>();
    pointLight->location = Eigen::Vector3f(5.0f, -10.0f, -5.0f);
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

            float closest = std::numeric_limits<float>::max();
            bool hit = false;
            Eigen::Vector3f hitPoint;
            Eigen::Vector3f hitNormal;
            Eigen::Vector3f colour;
            std::shared_ptr<BaseObject> hitObject;

            for (const auto &object : objects) {
                Eigen::Vector3f p, n, c;
                if (object->testIntersections(ray, p, n, c)) {
                    float dist = (p - ray.origin).norm();
                    minDist = std::min(minDist, dist);
                    maxDist = std::max(maxDist, dist);
                    if (dist < closest) {
                        closest = dist;
                        hit = true;
                        hitPoint = p;
                        hitNormal = n;
                        colour = c;
                        hitObject = object;
                    }
                }
            }

            if (hit) {
                float totalIntensity = 0.0f;
                for (const auto &light : lights) {
                    float intensity;
                    Eigen::Vector3f lightColour;
                    if (light->computeIllumination(hitPoint, hitNormal, objects,
                                                   hitObject, lightColour,
                                                   intensity)) {
                        totalIntensity += intensity;
                    }
                }
                totalIntensity = std::min(totalIntensity, 1.0f);
                outputImage.setPixel(x, y, colour.x() * totalIntensity,
                                     colour.y() * totalIntensity,
                                     colour.z() * totalIntensity);
            }
        }
    }

    std::cout << "Minimum distance: " << minDist
              << "  Maximum distance: " << maxDist << "\n";

    return true;
}
