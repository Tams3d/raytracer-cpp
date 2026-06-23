// Holds three color buffers (red, green, blue) and draws them to the screen

#include "Image.hpp"

Image::Image() {
    m_xSize = 0;
    m_ySize = 0;
    m_pTexture = nullptr;
    m_pRenderer = nullptr;
    m_pixelFormat = nullptr;
}

Image::~Image() {
    if (m_pTexture != nullptr) {
        SDL_DestroyTexture(m_pTexture);
    }
}

void Image::init(int xSize, int ySize, SDL_Renderer *pRenderer) {
    m_xSize = xSize;
    m_ySize = ySize;
    m_pRenderer = pRenderer;

    // Make room for every pixel in each color channel
    m_rChannel.resize(xSize, std::vector<double>(ySize, 0.0));
    m_gChannel.resize(xSize, std::vector<double>(ySize, 0.0));
    m_bChannel.resize(xSize, std::vector<double>(ySize, 0.0));

    initTexture();
}
int Image::getXSize() {
    return m_xSize;
}
int Image::getYSize() {
    return m_ySize;
}
void Image::setPixel(int x, int y, double red, double green, double blue) {
    // Store color values (0.0 to 1.0) for this pixel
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
    size_t pixelCount = (size_t)m_xSize * (size_t)m_ySize;
    Uint32 *tempPixels = new Uint32[pixelCount];
    memset(tempPixels, 0, pixelCount * sizeof(Uint32));

    // Convert every pixel from (r,g,b) doubles into one Uint32 color
    for (int y = 0; y < m_ySize; y++) {
        for (int x = 0; x < m_xSize; x++) {
            tempPixels[y * m_xSize + x] = convertColor(
                m_rChannel[x][y], m_gChannel[x][y], m_bChannel[x][y]);
        }
    }

    // Send the pixels to the texture
    int pitch = (int)((size_t)m_xSize * sizeof(Uint32));
    SDL_UpdateTexture(m_pTexture, nullptr, tempPixels, pitch);

    delete[] tempPixels;

    // Draw the texture onto the window
    SDL_FRect srcRect, bounds;
    srcRect.x = 0;
    srcRect.y = 0;
    srcRect.w = (float)m_xSize;
    srcRect.h = (float)m_ySize;
    bounds = srcRect;
    SDL_RenderTexture(m_pRenderer, m_pTexture, &srcRect, &bounds);
}

// Set up the SDL texture that we'll copy pixels into
void Image::initTexture() {
    if (m_pTexture != nullptr) {
        SDL_DestroyTexture(m_pTexture);
    }

    // write pixels into every frame
    m_pTexture =
        SDL_CreateTexture(m_pRenderer, SDL_PIXELFORMAT_RGBX8888,
                          SDL_TEXTUREACCESS_STREAMING, m_xSize, m_ySize);

    // RGB values into pixels
    m_pixelFormat = SDL_GetPixelFormatDetails(SDL_PIXELFORMAT_RGBX8888);
}

// Take a 0-1 color and turn it into a single pixel value
Uint32 Image::convertColor(double red, double green, double blue) {
    // Keep the value between 0 and 1, then multiply by 255
    auto r =
        static_cast<Uint8>((red < 0.0 ? 0.0 : (red > 1.0 ? 1.0 : red)) * 255.0);
    auto g = static_cast<Uint8>(
        (green < 0.0 ? 0.0 : (green > 1.0 ? 1.0 : green)) * 255.0);
    auto b = static_cast<Uint8>((blue < 0.0 ? 0.0 : (blue > 1.0 ? 1.0 : blue)) *
                                255.0);

    // Pack r, g, b into one Uint32 in the right order for the texture
    return SDL_MapRGB(m_pixelFormat, nullptr, r, g, b);
}