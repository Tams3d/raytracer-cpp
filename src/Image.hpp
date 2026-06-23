#ifndef IMAGE_HPP
#define IMAGE_HPP

#include <SDL3/SDL.h>
#include <vector>

class Image {
    public:
        Image();
        ~Image();

        void init(int xSize, int ySize, SDL_Renderer *pRenderer);

        void resize(int xSize, int ySize);

        void setPixel(int x, int y, double red, double green, double blue);

        void display();

        void releaseTexture();

        int getXSize() const;
        int getYSize() const;

        void initTexture();

        Uint32 convertColor(double red, double green, double blue);

    private:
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