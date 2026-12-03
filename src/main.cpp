//[CLAUDE] = agregado o modificado por Claude
#include <SDL.h>
#include <iostream>
#include "../include/engine/drawer.hpp"
#include "../include/engine/obj.hpp"
#include "../include/engine/visuals.hpp"   // [CLAUDE] parte visual (visuals.hpp / visuals.cpp)
#include <cstdio> 

double updateFPS() {
    static Uint64 lastTime = SDL_GetPerformanceCounter();
    static int frames = 0;
    static double fps = 0;

    frames++;
    Uint64 now = SDL_GetPerformanceCounter();
    double elapsed = (double)(now - lastTime) / SDL_GetPerformanceFrequency();
    if (elapsed >= 0.5) {
        fps = frames / elapsed;
        frames = 0;
        lastTime = now;
    }
    return fps;
}

int main(int argc, char* argv[]) {

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init: " << SDL_GetError() << std::endl;
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("Doble Pendulo",
                                          SDL_WINDOWPOS_CENTERED,
                                          SDL_WINDOWPOS_CENTERED,
                                          900, 700,
                                          SDL_WINDOW_SHOWN);

    SDL_SetHint(SDL_HINT_RENDER_DRIVER, "software");
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, 0);
    if (!renderer) renderer = SDL_CreateRenderer(window, -1, 0);
    if (!renderer) {
        std::cerr << "SDL_CreateRenderer: " << SDL_GetError() << std::endl;
        return 1;
    }

    bool running = true;
    bool paused  = false;
    SDL_Event event;

    System sys = System(450, 280);

    SystemState conditions = {1,0,0,0,0,0,150,90,20,5,9.8};
    sys.init(conditions);

    Drawer draw = Drawer(renderer);         
    Visuals vis(renderer);                   // [CLAUDE] dibujo mejorado

    Uint64 now = SDL_GetPerformanceCounter();
    Uint64 last = 0;
    double deltaTime = 0;

    while (running){

        while(SDL_PollEvent(&event)){
            switch (event.type)
            {
            case SDL_QUIT:
                running = false;
                break;
            case SDL_KEYDOWN:
                if (event.key.keysym.sym == SDLK_ESCAPE) running = false;
                else if (event.key.keysym.sym == SDLK_SPACE) paused = !paused;
                else if (event.key.keysym.sym == SDLK_r) {
                    sys.init(conditions);
                    vis.clearTrails();
                }
                break;
            default:
                break;
            }
        }

        last = now;
        now = SDL_GetPerformanceCounter();
        deltaTime = static_cast<double>(now - last) / SDL_GetPerformanceFrequency();
        if (deltaTime > 0.05) deltaTime = 0.05;

        // ===== [CLAUDE] INICIO: dibujo mejorado (usa Visuals) =====
        vis.drBackground(sys.getCenter(), sys.getState1(), sys.getState2());
        vis.drTrails();
        vis.drLines(sys.getCenter(), sys.getState1(), sys.getState2());
        vis.drMass1(sys.getState1(), sys.getCenter());
        vis.drMass2(sys.getState1(), sys.getState2(), sys.getCenter());
        vis.drInfo(sys.getState1(), sys.getState2());
        SDL_RenderPresent(renderer);
        // ===== [CLAUDE] FIN: dibujo mejorado =====
        
        char title[64];
        snprintf(title, sizeof(title), "Doble Pendulo - %.0f FPS", updateFPS());
        SDL_SetWindowTitle(window, title);

        if (!paused) {
            int steps = 12;
            for(int i=0; i<steps; i++){
                sys.update(deltaTime/steps);
            }
            vis.updateTrails(sys.getCenter(), sys.getState1(), sys.getState2());
        }
    }

    vis.release();                   
    SDL_DestroyRenderer(renderer);   
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
