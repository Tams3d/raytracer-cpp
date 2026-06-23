#include "Scene.hpp"
#include "Image.hpp"

Scene::Scene() {}

bool Scene::render(Image &outputImage) {
    int xSize = outputImage.getXSize();
    int ySize = outputImage.getYSize();

    for (int x = 0; x < xSize; x++) {
        for (int y = 0; y < ySize; y++) {
            double red = (double)x / xSize;
            double green = (double)y / ySize;
            outputImage.setPixel(x, y, red, green, 0);
        }
    }

    return true;
}