#ifndef CAPP_HPP
#define CAPP_HPP

#include "./Image.hpp"
#include "Scene.hpp"
#include <SDL3/SDL.h>

class CApp {
    public:
        CApp();
        ~CApp() = default;

        int onExecute();
        bool onInit();
        void onEvent(const SDL_Event *event);
        void onLoop();
        void onRender();
        void onExit();

        Image mImage;
        Scene mScene;

    private:
        bool isRunning;
        SDL_Window *pWindow;
        SDL_Renderer *pRenderer;
};

#endif
