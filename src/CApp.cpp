#include "CApp.hpp"

CApp::CApp() {
    isRunning = true;
    pWindow = nullptr;
    pRenderer = nullptr;
}

bool CApp::onInit() {
    // Start SDL video. Returns true if it worked
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return false;
    }

    int width = 800;
    int height = 800;

    // Make a window. 0 means no special options
    pWindow = SDL_CreateWindow("RayTracer", width, height, 0);

    if (!pWindow) {
        SDL_Log("Window creation failed: %s", SDL_GetError());
        return false;
    }

    // Make a renderer for the window. nullptr would choose the best
    pRenderer = SDL_CreateRenderer(pWindow, nullptr);

    if (!pRenderer) {
        SDL_Log("Renderer creation failed: %s", SDL_GetError());

        SDL_DestroyWindow(pWindow);
        pWindow = nullptr;

        SDL_Quit();
        return false;
    }

    // Set up the image buffer and draw a test gradient
    m_image.init(width, height, pRenderer);

    return true;
}

// The main loop. Runs until the user closes the window
int CApp::onExceute() {
    SDL_Event event;

    if (!onInit()) {
        return -1;
    }

    while (isRunning) {
        // Handle all pending events (like close button)
        while (SDL_PollEvent(&event)) {
            onEvent(&event);
        }

        onLoop();
        onRender();
    }

    onExit();

    return 0;
}

void CApp::onEvent(const SDL_Event *event) {
    if (event->type == SDL_EVENT_QUIT) {
        isRunning = false;
    }
}

void CApp::onLoop() {}

void CApp::onRender() {
    // Clear window to black, then draw the image on top
    SDL_SetRenderDrawColor(pRenderer, 0, 0, 0, 255);
    SDL_RenderClear(pRenderer);
    m_scene.render(m_image);
    m_image.display();
    SDL_RenderPresent(pRenderer);
}

// Clean up everything before exiting
void CApp::onExit() {
    // Destroy texture before renderer (renderer owns the texture)
    m_image.releaseTexture();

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