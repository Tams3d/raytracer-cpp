// Manages the app window, drawing, and the main loop

#ifndef CAPP_H
#define CAPP_H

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

        bool mJustResized = false;
        Image mImage;
        Scene mScene;

    private:
        static bool onResizeEvent(void *userdata, SDL_Event *event);

        bool isRunning;
        SDL_Window *pWindow;
        SDL_Renderer *pRenderer;
};

#endif