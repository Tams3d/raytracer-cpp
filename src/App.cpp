#include "App.hpp"
#include "SDL3/SDL_render.h"

App::App() : isRunning(true), pWindow(nullptr), pRenderer(nullptr) {}

bool App::onInit() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return false;
    }

    pWindow = SDL_CreateWindow("RayTracer", 960, 540, 0);
    if (!pWindow) {
        SDL_Log("Window creation failed: %s", SDL_GetError());
        SDL_Quit();
        return false;
    }

    pRenderer = SDL_CreateRenderer(pWindow, nullptr);
    if (!pRenderer) {
        SDL_Log("Renderer creation failed: %s", SDL_GetError());
        SDL_DestroyWindow(pWindow);
        pWindow = nullptr;
        SDL_Quit();
        return false;
    }

    int width, height;
    SDL_GetWindowSizeInPixels(pWindow, &width, &height);
    mImage.init(width, height, pRenderer);

    mScene.render(mImage);
    mImage.display();
    SDL_RenderPresent(pRenderer);

    return true;
}

int App::onExecute() {
    if (!onInit()) {
        return -1;
    }

    SDL_Event event;
    while (isRunning) {
        while (SDL_PollEvent(&event)) {
            onEvent(&event);
        }
        onLoop();
        onRender();
    }

    onExit();
    return 0;
}

void App::onEvent(const SDL_Event *event) {
    if (event->type == SDL_EVENT_QUIT) {
        isRunning = false;
    }
}

void App::onLoop() {}

void App::onRender() {
    mImage.display();
    SDL_RenderPresent(pRenderer);
}

void App::onExit() {
    mImage.releaseTexture();

    if (pRenderer) {
        SDL_DestroyRenderer(pRenderer);
        pRenderer = nullptr;
    }

    if (pWindow) {
        SDL_DestroyWindow(pWindow);
        pWindow = nullptr;
    }

    SDL_Quit();
}
