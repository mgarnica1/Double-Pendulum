#pragma once
// ###########################################################################
//  [CLAUDE] Este archivo completo fue hecho por Claude.
//  Parte visual (optimizada): fondo cacheado en textura, bolas como sprites,
//  texto con atlas de glifos, estelas cortas y paneles de datos.
//  Tu clase Drawer (drawer.hpp / drawer.cpp) quedo intacta.
// ###########################################################################
#include <SDL.h>
#include <deque>
#include <map>
#include "obj.hpp"   // ObjState y Vec2

struct TrailPoint { float x, y, hue; };
struct Sprite { SDL_Texture* tex; int half; };

class Visuals {
    private:
        SDL_Renderer* rend;
        int w, h;
        unsigned long frame;
        std::deque<TrailPoint> trail1, trail2;

        // caches de texturas (se crean una vez)
        SDL_Texture* bgTex;     // fondo + titulo + circulos guia
        SDL_Texture* atlas;     // glifos de la fuente
        bool bgFailed;
        bool bgValid;
        long double bgCx, bgCy;
        double bgL1, bgL2;
        std::map<int, Sprite> sprites;   // bolas ya generadas

        void paintBackground(Vec2 cent, ObjState m1, ObjState m2);
        void ball(int cx, int cy, int r, int colorIdx);
    public:
        Visuals(SDL_Renderer* rend);
        ~Visuals();
        Visuals(const Visuals&) = delete;
        Visuals& operator=(const Visuals&) = delete;
        Visuals(Visuals&&) = default;

        void release();                                        // liberar texturas ANTES de destruir el renderer
        void drBackground(Vec2 cent, ObjState m1, ObjState m2); // fondo cacheado
        void updateTrails(Vec2 cent, ObjState m1, ObjState m2);
        void drTrails();                                       // estelas de colores
        void drLines(Vec2 cent, ObjState m1, ObjState m2);     // varillas + pivote
        void drMass1(ObjState m, Vec2 cent);                   // masa 1 (sprite)
        void drMass2(ObjState m1, ObjState m2, Vec2 cent);     // masa 2 (sprite)
        void drInfo(ObjState m1, ObjState m2);                 // paneles de datos
        void clearTrails();
};
