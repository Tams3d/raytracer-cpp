#ifndef SCENE_HPP
#define SCENE_HPP

#include "Camera.hpp"
#include "Image.hpp"
#include "SphereObj.hpp"
#include <SDL3/SDL.h>

class Scene {
    public:
        Scene();

        bool render(Image &outputImage);

    private:
        Camera camera;
        SphereObj testSphere;
};

#endif
