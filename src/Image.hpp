// Stores the image as RGB color channels
// Converts them to pixels and draws them on screen with SDL

#ifndef IMAGE_HPP
#define IMAGE_HPP

#include <SDL3/SDL.h>
#include <vector>

class Image {
    public:
        Image();
        ~Image();

        void init(int xSize, int ySize, SDL_Renderer *pRenderer);
        void setPixel(int x, int y, double red, double green, double blue);
        void display();
        void releaseTexture();

        int getXSize();
        int getYSize();

    private:
        void initTexture();
        Uint32 convertColor(double red, double green, double blue);

        int m_xSize;
        int m_ySize;
        std::vector<std::vector<double>> m_rChannel;
        std::vector<std::vector<double>> m_gChannel;
        std::vector<std::vector<double>> m_bChannel;
        SDL_Texture *m_pTexture;
        SDL_Renderer *m_pRenderer;
        const SDL_PixelFormatDetails *m_pixelFormat;
};

#endif
