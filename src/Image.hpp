#ifndef IMAGE_HPP
#define IMAGE_HPP

#include <SDL3/SDL.h>
#include <vector>

class Image {
    public:
        Image();
        ~Image();

        void init(int width, int height, SDL_Renderer *renderer);
        void resize(int width, int height);
        void setPixel(int x, int y, float red, float green, float blue);
        void display();
        void releaseTexture();

        int getXSize() const;
        int getYSize() const;

    private:
        void initTexture();
        Uint32 convertColor(float red, float green, float blue);

        int xSize;
        int ySize;

        std::vector<float> rChannel;
        std::vector<float> gChannel;
        std::vector<float> bChannel;

        SDL_Texture *pTexture;
        SDL_Renderer *pRenderer;

        const SDL_PixelFormatDetails *pixelFormat;
};

#endif
