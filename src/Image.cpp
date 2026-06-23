// Holds three color buffers (red, green, blue) and draws them to the screen

#include "Image.hpp"
#include <algorithm>

Image::Image()
    : m_xSize(0), m_ySize(0), m_pTexture(nullptr), m_pRenderer(nullptr),
      m_pixelFormat(nullptr) {}

Image::~Image() {
    releaseTexture();
}

void Image::init(int xSize, int ySize, SDL_Renderer *pRenderer) {
    m_pRenderer = pRenderer;
    resize(xSize, ySize);
}

void Image::resize(int xSize, int ySize) {
    if (m_pRenderer == nullptr)
        return;

    m_xSize = xSize;
    m_ySize = ySize;

    m_rChannel.assign(xSize, std::vector<double>(ySize, 0.0));
    m_gChannel.assign(xSize, std::vector<double>(ySize, 0.0));
    m_bChannel.assign(xSize, std::vector<double>(ySize, 0.0));

    initTexture();
}

int Image::getXSize() const {
    return m_xSize;
}

int Image::getYSize() const {
    return m_ySize;
}

void Image::setPixel(int x, int y, double red, double green, double blue) {
    m_rChannel[x][y] = red;
    m_gChannel[x][y] = green;
    m_bChannel[x][y] = blue;
}

void Image::releaseTexture() {
    if (m_pTexture != nullptr) {
        SDL_DestroyTexture(m_pTexture);
        m_pTexture = nullptr;
    }
}

// Turn all the stored colors into pixels and show them on screen
void Image::display() {
    std::vector<Uint32> tempPixels((size_t)m_xSize * (size_t)m_ySize, 0);

    for (int y = 0; y < m_ySize; y++) {
        for (int x = 0; x < m_xSize; x++) {
            tempPixels[y * m_xSize + x] = convertColor(
                m_rChannel[x][y], m_gChannel[x][y], m_bChannel[x][y]);
        }
    }

    int pitch = (int)((size_t)m_xSize * sizeof(Uint32));
    SDL_UpdateTexture(m_pTexture, nullptr, tempPixels.data(), pitch);

    SDL_FRect srcRect = {0, 0, (float)m_xSize, (float)m_ySize};
    SDL_RenderTexture(m_pRenderer, m_pTexture, &srcRect, &srcRect);
}

// Set up the SDL texture that we'll copy pixels into
void Image::initTexture() {
    releaseTexture();

    m_pTexture =
        SDL_CreateTexture(m_pRenderer, SDL_PIXELFORMAT_RGBX8888,
                          SDL_TEXTUREACCESS_STREAMING, m_xSize, m_ySize);

    m_pixelFormat = SDL_GetPixelFormatDetails(SDL_PIXELFORMAT_RGBX8888);
}

// Take a 0-1 color and turn it into a single pixel value
Uint32 Image::convertColor(double red, double green, double blue) {
    auto r = static_cast<Uint8>(std::clamp(red, 0.0, 1.0) * 255.0);
    auto g = static_cast<Uint8>(std::clamp(green, 0.0, 1.0) * 255.0);
    auto b = static_cast<Uint8>(std::clamp(blue, 0.0, 1.0) * 255.0);
    return SDL_MapRGB(m_pixelFormat, nullptr, r, g, b);
}