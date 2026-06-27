#ifndef SCENE_HPP
#define SCENE_HPP

#include "BaseLight.hpp"
#include "BaseObject.hpp"
#include "Camera.hpp"
#include "Image.hpp"
#include "PointLight.hpp"

#include <memory>
#include <vector>

class Scene {
    public:
        Scene();

        bool render(Image &outputImage);

    private:
        Camera camera;
        std::vector<std::shared_ptr<BaseObject>> objects;
        std::vector<std::shared_ptr<BaseLight>> lights;
};

#endif