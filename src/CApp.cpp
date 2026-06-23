#include "CApp.hpp"

CApp::CApp() : isRunning(true), pWindow(nullptr), pRenderer(nullptr) {}

bool CApp::onResizeEvent(void *userdata, SDL_Event *event) {
    if (event->type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) {
        auto *app = static_cast<CApp *>(userdata);
        app->mImage.resize(event->window.data1, event->window.data2);
        app->mJustResized = true;
        app->onRender();
    }
    return true;
}

bool CApp::onInit() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return false;
    }

    int width = 960;
    int height = 540;

    pWindow =
        SDL_CreateWindow("RayTracer", width, height, SDL_WINDOW_RESIZABLE);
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

    SDL_GetWindowSizeInPixels(pWindow, &width, &height);
    mImage.init(width, height, pRenderer);

    // Runs inside the OS modal resize loop for live updates while dragging
    SDL_AddEventWatch(onResizeEvent, this);

    return true;
}

int CApp::onExecute() {
    if (!onInit()) {
        return -1;
    }

    SDL_Event event;
    while (isRunning) {
        while (SDL_PollEvent(&event)) {
            onEvent(&event);
        }
        onLoop();
        if (!mJustResized)
            onRender();
        mJustResized = false;
    }

    onExit();
    return 0;
}

void CApp::onEvent(const SDL_Event *event) {
    if (event->type == SDL_EVENT_QUIT) {
        isRunning = false;
    }
    // SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED handled by onResizeEvent
}

void CApp::onLoop() {}

void CApp::onRender() {
    SDL_SetRenderDrawColor(pRenderer, 0, 0, 0, 255);
    SDL_RenderClear(pRenderer);
    mScene.render(mImage);
    mImage.display();
    SDL_RenderPresent(pRenderer);
}

void CApp::onExit() {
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