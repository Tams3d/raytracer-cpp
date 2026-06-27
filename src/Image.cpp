#include "Image.hpp"
#include <algorithm>

Image::Image()
    : xSize(0), ySize(0), pTexture(nullptr), pRenderer(nullptr),
      pixelFormat(nullptr) {}

Image::~Image() {
    releaseTexture();
}

void Image::init(int width, int height, SDL_Renderer *renderer) {
    pRenderer = renderer;
    resize(width, height);
}

void Image::resize(int width, int height) {
    if (pRenderer == nullptr)
        return;

    xSize = width;
    ySize = height;

    size_t count = (size_t)xSize * (size_t)ySize;
    rChannel.assign(count, 0.0f);
    gChannel.assign(count, 0.0f);
    bChannel.assign(count, 0.0f);

    initTexture();
}

int Image::getXSize() const {
    return xSize;
}

int Image::getYSize() const {
    return ySize;
}

void Image::setPixel(int x, int y, float red, float green, float blue) {
    size_t index = (size_t)y * (size_t)xSize + (size_t)x;
    rChannel[index] = red;
    gChannel[index] = green;
    bChannel[index] = blue;
}

void Image::releaseTexture() {
    if (pTexture != nullptr) {
        SDL_DestroyTexture(pTexture);
        pTexture = nullptr;
    }
}

void Image::display() {
    size_t pixelCount = (size_t)xSize * (size_t)ySize;
    std::vector<Uint32> tempPixels(pixelCount, 0);

    for (size_t i = 0; i < pixelCount; i++) {
        tempPixels[i] = convertColor(rChannel[i], gChannel[i], bChannel[i]);
    }

    int pitch = (int)((size_t)xSize * sizeof(Uint32));
    SDL_UpdateTexture(pTexture, nullptr, tempPixels.data(), pitch);

    SDL_FRect srcRect = {0, 0, (float)xSize, (float)ySize};
    SDL_RenderTexture(pRenderer, pTexture, &srcRect, &srcRect);
}

void Image::initTexture() {
    releaseTexture();

    pTexture = SDL_CreateTexture(pRenderer, SDL_PIXELFORMAT_RGBX8888,
                                 SDL_TEXTUREACCESS_STREAMING, xSize, ySize);

    pixelFormat = SDL_GetPixelFormatDetails(SDL_PIXELFORMAT_RGBX8888);
}

Uint32 Image::convertColor(float red, float green, float blue) {
    auto r = static_cast<Uint8>(std::clamp(red, 0.0f, 1.0f) * 255.0f);
    auto g = static_cast<Uint8>(std::clamp(green, 0.0f, 1.0f) * 255.0f);
    auto b = static_cast<Uint8>(std::clamp(blue, 0.0f, 1.0f) * 255.0f);
    return SDL_MapRGB(pixelFormat, nullptr, r, g, b);
}
