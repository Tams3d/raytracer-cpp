#ifndef SCENE_H
#define SCENE_H

#include "Image.hpp"
#include <SDL3/SDL.h>
#include <vector>

class Scene {
    public:
        Scene();

        bool render(Image &outputImage);

    private:
};
#endif