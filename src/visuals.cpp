// ###########################################################################
//  [CLAUDE] Este archivo completo fue hecho por Claude.
//  Parte visual del doble pendulo (version optimizada).
// ###########################################################################
#include <SDL.h>
#include "../include/engine/visuals.hpp"
#include <cmath>
#include <algorithm>
#include <cstdio>
#include <cctype>
#include <string>

// ---- Ajustes de rendimiento / calidad -----------
static const size_t TRAIL1_LEN = 50;    // puntos de la estela de la masa 1
static const size_t TRAIL2_LEN = 160;   // puntos de la estela de la masa 2
static const int    GLOW_SIZE  = 14;    // radio del halo de las bolas (px)
// ---------------------------------------------------------------------------

namespace {

const double PI = 3.14159265358979323846;

// Posicion relativa de una masa respecto a su punto de sujecion
Vec2 rec(ObjState a){
    long double y = a.l * std::cos(a.th);
    long double x = a.l * std::sin(a.th);
    Vec2 coord = {x,y};
    return coord;
}

// Fuente bitmap 5x7 (cada fila son 5 bits, el bit mas alto es el pixel izquierdo)
struct Glyph { char c; unsigned char r[7]; };

const Glyph FONT[] = {
    {' ', {0,0,0,0,0,0,0}},
    {'.', {0,0,0,0,0,0b01100,0b01100}},
    {'-', {0,0,0,0b11111,0,0,0}},
    {'+', {0,0b00100,0b00100,0b11111,0b00100,0b00100,0}},
    {':', {0,0b01100,0b01100,0,0b01100,0b01100,0}},
    {'/', {0b00001,0b00001,0b00010,0b00100,0b01000,0b10000,0b10000}},
    {'^', {0b00100,0b01010,0b10001,0,0,0,0}},
    {'=', {0,0,0b11111,0,0b11111,0,0}},
    {'(', {0b00010,0b00100,0b01000,0b01000,0b01000,0b00100,0b00010}},
    {')', {0b01000,0b00100,0b00010,0b00010,0b00010,0b00100,0b01000}},
    {'0', {0b01110,0b10001,0b10011,0b10101,0b11001,0b10001,0b01110}},
    {'1', {0b00100,0b01100,0b00100,0b00100,0b00100,0b00100,0b01110}},
    {'2', {0b01110,0b10001,0b00001,0b00010,0b00100,0b01000,0b11111}},
    {'3', {0b11110,0b00001,0b00001,0b01110,0b00001,0b00001,0b11110}},
    {'4', {0b00010,0b00110,0b01010,0b10010,0b11111,0b00010,0b00010}},
    {'5', {0b11111,0b10000,0b11110,0b00001,0b00001,0b10001,0b01110}},
    {'6', {0b00110,0b01000,0b10000,0b11110,0b10001,0b10001,0b01110}},
    {'7', {0b11111,0b00001,0b00010,0b00100,0b01000,0b01000,0b01000}},
    {'8', {0b01110,0b10001,0b10001,0b01110,0b10001,0b10001,0b01110}},
    {'9', {0b01110,0b10001,0b10001,0b01111,0b00001,0b00010,0b01100}},
    {'A', {0b01110,0b10001,0b10001,0b11111,0b10001,0b10001,0b10001}},
    {'B', {0b11110,0b10001,0b10001,0b11110,0b10001,0b10001,0b11110}},
    {'C', {0b01110,0b10001,0b10000,0b10000,0b10000,0b10001,0b01110}},
    {'D', {0b11110,0b10001,0b10001,0b10001,0b10001,0b10001,0b11110}},
    {'E', {0b11111,0b10000,0b10000,0b11110,0b10000,0b10000,0b11111}},
    {'F', {0b11111,0b10000,0b10000,0b11110,0b10000,0b10000,0b10000}},
    {'G', {0b01110,0b10001,0b10000,0b10111,0b10001,0b10001,0b01111}},
    {'H', {0b10001,0b10001,0b10001,0b11111,0b10001,0b10001,0b10001}},
    {'I', {0b01110,0b00100,0b00100,0b00100,0b00100,0b00100,0b01110}},
    {'J', {0b00111,0b00010,0b00010,0b00010,0b00010,0b10010,0b01100}},
    {'K', {0b10001,0b10010,0b10100,0b11000,0b10100,0b10010,0b10001}},
    {'L', {0b10000,0b10000,0b10000,0b10000,0b10000,0b10000,0b11111}},
    {'M', {0b10001,0b11011,0b10101,0b10101,0b10001,0b10001,0b10001}},
    {'N', {0b10001,0b11001,0b10101,0b10011,0b10001,0b10001,0b10001}},
    {'O', {0b01110,0b10001,0b10001,0b10001,0b10001,0b10001,0b01110}},
    {'P', {0b11110,0b10001,0b10001,0b11110,0b10000,0b10000,0b10000}},
    {'Q', {0b01110,0b10001,0b10001,0b10001,0b10101,0b10010,0b01101}},
    {'R', {0b11110,0b10001,0b10001,0b11110,0b10100,0b10010,0b10001}},
    {'S', {0b01111,0b10000,0b10000,0b01110,0b00001,0b00001,0b11110}},
    {'T', {0b11111,0b00100,0b00100,0b00100,0b00100,0b00100,0b00100}},
    {'U', {0b10001,0b10001,0b10001,0b10001,0b10001,0b10001,0b01110}},
    {'V', {0b10001,0b10001,0b10001,0b10001,0b10001,0b01010,0b00100}},
    {'W', {0b10001,0b10001,0b10001,0b10101,0b10101,0b10101,0b01010}},
    {'X', {0b10001,0b10001,0b01010,0b00100,0b01010,0b10001,0b10001}},
    {'Y', {0b10001,0b10001,0b01010,0b00100,0b00100,0b00100,0b00100}},
    {'Z', {0b11111,0b00001,0b00010,0b00100,0b01000,0b10000,0b11111}},
};
const int FONT_N = (int)(sizeof(FONT) / sizeof(FONT[0]));

int glyphIndex(char c){
    c = (char)std::toupper((unsigned char)c);
    for (int i = 0; i < FONT_N; i++)
        if (FONT[i].c == c) return i;
    return 0; // espacio si no existe
}

// Atlas: una sola textura con todos los glifos en blanco (5x7 px cada uno)
SDL_Texture* makeAtlas(SDL_Renderer* rend){
    SDL_Surface* s = SDL_CreateRGBSurfaceWithFormat(0, 5*FONT_N, 7, 32, SDL_PIXELFORMAT_ARGB8888);
    if (!s) return nullptr;
    Uint32* px = (Uint32*)s->pixels;
    int stride = s->pitch / 4;
    for (int i = 0; i < FONT_N; i++)
        for (int row = 0; row < 7; row++)
            for (int bit = 0; bit < 5; bit++){
                bool on = FONT[i].r[row] & (1 << (4 - bit));
                px[row*stride + i*5 + bit] = on ? 0xFFFFFFFFu : 0x00000000u;
            }
    SDL_Texture* t = SDL_CreateTextureFromSurface(rend, s);
    SDL_FreeSurface(s);
    if (t) SDL_SetTextureBlendMode(t, SDL_BLENDMODE_BLEND);
    return t;
}

void drText(SDL_Renderer* rend, SDL_Texture* atlas, int x, int y,
            const std::string& s, int scale, SDL_Color col){
    int cx = x;
    if (atlas){
        // rapido: una copia de textura por letra
        SDL_SetTextureColorMod(atlas, col.r, col.g, col.b);
        SDL_SetTextureAlphaMod(atlas, col.a);
        for (char ch : s){
            int idx = glyphIndex(ch);
            if (idx != 0){
                SDL_Rect src = { idx*5, 0, 5, 7 };
                SDL_Rect dst = { cx, y, 5*scale, 7*scale };
                SDL_RenderCopy(rend, atlas, &src, &dst);
            }
            cx += 6*scale;
        }
        return;
    }
    // lento (solo si no se pudo crear el atlas): un rectangulo por pixel
    SDL_SetRenderDrawColor(rend, col.r, col.g, col.b, col.a);
    for (char ch : s){
        const unsigned char* g = FONT[glyphIndex(ch)].r;
        for (int row = 0; row < 7; row++)
            for (int bit = 0; bit < 5; bit++)
                if (g[row] & (1 << (4 - bit))){
                    SDL_Rect px = { cx + bit*scale, y + row*scale, scale, scale };
                    SDL_RenderFillRect(rend, &px);
                }
        cx += 6*scale;
    }
}

// Disco relleno (solo para el pivote, es pequeno)
void drDisc(SDL_Renderer* rend, int cx, int cy, int r){
    for (int dy = -r; dy <= r; dy++){
        int dx = (int)std::sqrt((double)(r*r - dy*dy));
        SDL_RenderDrawLine(rend, cx - dx, cy + dy, cx + dx, cy + dy);
    }
}

void thickLine(SDL_Renderer* rend, float x1, float y1, float x2, float y2, int half){
    float dx = x2 - x1, dy = y2 - y1;
    float len = std::sqrt(dx*dx + dy*dy);
    if (len < 0.001f) return;
    float nx = -dy/len, ny = dx/len;
    for (int o = -half; o <= half; o++)
        SDL_RenderDrawLine(rend, (int)(x1 + nx*o), (int)(y1 + ny*o),
                                 (int)(x2 + nx*o), (int)(y2 + ny*o));
}

void hsv2rgb(float h, float s, float v, Uint8& r, Uint8& g, Uint8& b){
    float c = v*s;
    float x = c * (1.0f - std::fabs(std::fmod(h/60.0f, 2.0f) - 1.0f));
    float m = v - c;
    float rr=0, gg=0, bb=0;
    int sec = (int)(h/60.0f) % 6;
    switch (sec){
        case 0: rr=c; gg=x; break;
        case 1: rr=x; gg=c; break;
        case 2: gg=c; bb=x; break;
        case 3: gg=x; bb=c; break;
        case 4: rr=x; bb=c; break;
        default: rr=c; bb=x; break;
    }
    r = (Uint8)((rr+m)*255); g = (Uint8)((gg+m)*255); b = (Uint8)((bb+m)*255);
}

const SDL_Color COLORS[2] = {
    {255, 170,  70, 255},   // masa 1
    { 90, 210, 255, 255},   // masa 2
};
const SDL_Color COL_ROD   = {205, 210, 225, 255};
const SDL_Color COL_LABEL = {140, 150, 178, 255};
const SDL_Color COL_VALUE = {240, 244, 255, 255};

float massRadius(const ObjState& m){
    return 6.0f + 2.0f * std::sqrt((float)m.m);
}

std::string fmt(const char* f, double v){
    char buf[64];
    std::snprintf(buf, sizeof(buf), f, v);
    return std::string(buf);
}

float clamp01(float v){ return v < 0 ? 0 : (v > 1 ? 1 : v); }
float lerp(float a, float b, float t){ return a + (b - a) * t; }

// Genera una vez el sprite de una bola (halo + borde + cuerpo + brillo)
Sprite makeBall(SDL_Renderer* rend, int r, SDL_Color c){
    Sprite sp = { nullptr, r + GLOW_SIZE + 1 };
    int half = sp.half;
    int sz = 2*half + 1;
    SDL_Surface* s = SDL_CreateRGBSurfaceWithFormat(0, sz, sz, 32, SDL_PIXELFORMAT_ARGB8888);
    if (!s) return sp;
    Uint32* px = (Uint32*)s->pixels;
    int stride = s->pitch / 4;

    for (int y = 0; y < sz; y++){
        for (int x = 0; x < sz; x++){
            float dx = (float)(x - half), dy = (float)(y - half);
            float d  = std::sqrt(dx*dx + dy*dy);

            // halo
            float ga = 0;
            if (d > r - 1 && d < r + GLOW_SIZE + 1){
                float t = clamp01(1.0f - (d - r) / (float)GLOW_SIZE);
                ga = 0.55f * t * t;
            }
            float gr = c.r, gg = c.g, gb = c.b;

            // cuerpo
            float cover = clamp01(r + 0.5f - d);
            float br = 0, bg = 0, bb = 0;
            if (cover > 0){
                float shade = 1.0f - 0.25f * clamp01((dx + dy) / (1.4f * r) * 0.5f + 0.5f);
                float hx = dx + r/3.0f, hy = dy + r/3.0f;
                float hl = clamp01(1.0f - std::sqrt(hx*hx + hy*hy) / (r * 0.85f));
                hl = hl * hl * 0.65f;
                float bt = clamp01(d - (r - 2.5f));    // borde oscuro
                br = lerp(c.r*shade*0.95f + 255*hl, c.r/3.0f, bt);
                bg = lerp(c.g*shade*0.95f + 255*hl, c.g/3.0f, bt);
                bb = lerp(c.b*shade*0.95f + 255*hl, c.b/3.0f, bt);
            }

            float oa = cover + ga * (1.0f - cover);
            float R = 0, G = 0, B = 0;
            if (oa > 0.001f){
                R = (br*cover + gr*ga*(1.0f - cover)) / oa;
                G = (bg*cover + gg*ga*(1.0f - cover)) / oa;
                B = (bb*cover + gb*ga*(1.0f - cover)) / oa;
            }
            auto b8 = [](float v){ return (Uint32)(v < 0 ? 0 : (v > 255 ? 255 : v)); };
            px[y*stride + x] = (b8(oa*255) << 24) | (b8(R) << 16) | (b8(G) << 8) | b8(B);
        }
    }
    sp.tex = SDL_CreateTextureFromSurface(rend, s);
    SDL_FreeSurface(s);
    if (sp.tex) SDL_SetTextureBlendMode(sp.tex, SDL_BLENDMODE_BLEND);
    return sp;
}

// Panel con los datos de una masa
void drPanel(SDL_Renderer* rend, SDL_Texture* atlas, int x, int y, int pw, int ph,
             const char* title, SDL_Color accent, const ObjState& m){
    SDL_SetRenderDrawColor(rend, 10, 12, 26, 215);
    SDL_Rect bg = {x, y, pw, ph};
    SDL_RenderFillRect(rend, &bg);
    SDL_SetRenderDrawColor(rend, accent.r, accent.g, accent.b, 150);
    SDL_RenderDrawRect(rend, &bg);
    SDL_SetRenderDrawColor(rend, accent.r, accent.g, accent.b, 255);
    SDL_Rect bar = {x, y, 5, ph};
    SDL_RenderFillRect(rend, &bar);

    drText(rend, atlas, x + 16, y + 10, std::string(title) + "  (M=" + fmt("%.1f", m.m) + ")", 2, accent);

    double th  = std::remainder((double)m.th, 2.0 * PI);   // angulo en (-pi, pi]
    double deg = th * 180.0 / PI;

    int lx = x + 16, vx = x + 150, ly = y + 40, step = 24;

    drText(rend, atlas, lx, ly, "ANGULO", 2, COL_LABEL);
    drText(rend, atlas, vx, ly, fmt("%+.3f", th) + " RAD (" + fmt("%+.1f", deg) + " DEG)", 2, COL_VALUE);

    drText(rend, atlas, lx, ly + step, "VELOCIDAD", 2, COL_LABEL);
    drText(rend, atlas, vx, ly + step, fmt("%+.3f", (double)m.vth) + " RAD/S", 2, COL_VALUE);

    drText(rend, atlas, lx, ly + 2*step, "ACELERACION", 2, COL_LABEL);
    drText(rend, atlas, vx, ly + 2*step, fmt("%+.3f", (double)m.dvth) + " RAD/S^2", 2, COL_VALUE);
}

} // namespace

// ---------------------------------------------------------------------------
//  Visuals
// ---------------------------------------------------------------------------
Visuals::Visuals(SDL_Renderer* rend):
    rend(rend), w(800), h(600), frame(0),
    bgTex(nullptr), atlas(nullptr), bgFailed(false), bgValid(false),
    bgCx(0), bgCy(0), bgL1(0), bgL2(0) {
    SDL_GetRendererOutputSize(rend, &w, &h);
    SDL_SetRenderDrawBlendMode(rend, SDL_BLENDMODE_BLEND);
    atlas = makeAtlas(rend);
}

Visuals::~Visuals(){ release(); }

void Visuals::release(){
    if (bgTex){ SDL_DestroyTexture(bgTex); bgTex = nullptr; }
    if (atlas){ SDL_DestroyTexture(atlas); atlas = nullptr; }
    for (auto& kv : sprites)
        if (kv.second.tex) SDL_DestroyTexture(kv.second.tex);
    sprites.clear();
}

void Visuals::clearTrails(){
    trail1.clear();
    trail2.clear();
}

// Dibuja el fondo completo (se ejecuta UNA vez y queda guardado en bgTex)
void Visuals::paintBackground(Vec2 cent, ObjState m1, ObjState m2){
    for (int y = 0; y < h; y++){
        float t = (float)y / (float)h;
        SDL_SetRenderDrawColor(rend, (Uint8)(16 - 11*t), (Uint8)(19 - 13*t), (Uint8)(38 - 24*t), 255);
        SDL_RenderDrawLine(rend, 0, y, w, y);
    }
    // circulos guia (alcance de cada masa) y linea vertical
    int cx = (int)cent.a1, cy = (int)cent.a2;
    SDL_SetRenderDrawColor(rend, 120, 140, 200, 28);
    for (int i = 0; i < 720; i++){
        double a = i * PI / 360.0;
        SDL_RenderDrawPoint(rend, cx + (int)(m1.l * std::cos(a)), cy + (int)(m1.l * std::sin(a)));
        SDL_RenderDrawPoint(rend, cx + (int)((m1.l + m2.l) * std::cos(a)),
                                  cy + (int)((m1.l + m2.l) * std::sin(a)));
    }
    SDL_SetRenderDrawColor(rend, 120, 140, 200, 35);
    SDL_RenderDrawLine(rend, cx, cy - (int)(m1.l + m2.l) - 10, cx, cy + (int)(m1.l + m2.l) + 10);

    drText(rend, atlas, 16, 14, "DOBLE PENDULO", 3, {235, 240, 255, 255});
    drText(rend, atlas, 16, 42, "ESPACIO: PAUSA   R: REINICIAR   ESC: SALIR", 1, COL_LABEL);
}

void Visuals::drBackground(Vec2 cent, ObjState m1, ObjState m2){
    if (!bgTex && !bgFailed){
        bgTex = SDL_CreateTexture(rend, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_TARGET, w, h);
        if (!bgTex) bgFailed = true;
    }
    if (bgTex){
        bool changed = !bgValid || cent.a1 != bgCx || cent.a2 != bgCy || m1.l != bgL1 || m2.l != bgL2;
        if (changed){
            if (SDL_SetRenderTarget(rend, bgTex) == 0){
                paintBackground(cent, m1, m2);
                SDL_SetRenderTarget(rend, nullptr);
                bgValid = true;
                bgCx = cent.a1; bgCy = cent.a2; bgL1 = m1.l; bgL2 = m2.l;
            } else {
                SDL_DestroyTexture(bgTex);
                bgTex = nullptr; bgFailed = true;
            }
        }
    }
    if (bgTex) SDL_RenderCopy(rend, bgTex, nullptr, nullptr);
    else       paintBackground(cent, m1, m2);   // plan B (lento): sin textura de destino
}

void Visuals::updateTrails(Vec2 cent, ObjState m1, ObjState m2){
    Vec2 r1 = rec(m1);
    Vec2 r2 = rec(m2);
    float hue = (float)(frame % 360);
    frame += 2;

    trail1.push_back({(float)(cent.a1 + r1.a1), (float)(cent.a2 + r1.a2), hue});
    trail2.push_back({(float)(cent.a1 + r1.a1 + r2.a1), (float)(cent.a2 + r1.a2 + r2.a2), hue});

    while (trail1.size() > TRAIL1_LEN) trail1.pop_front();
    while (trail2.size() > TRAIL2_LEN) trail2.pop_front();
}

void Visuals::drTrails(){
    auto draw = [&](const std::deque<TrailPoint>& tr, float maxAlpha, bool thick){
        size_t n = tr.size();
        for (size_t i = 1; i < n; i++){
            float age = (float)i / (float)n;          // 0 = viejo, 1 = nuevo
            Uint8 r, g, b;
            hsv2rgb(tr[i].hue, 0.65f, 1.0f, r, g, b);
            SDL_SetRenderDrawColor(rend, r, g, b, (Uint8)(maxAlpha * age * age));
            int x1 = (int)tr[i-1].x, y1 = (int)tr[i-1].y, x2 = (int)tr[i].x, y2 = (int)tr[i].y;
            SDL_RenderDrawLine(rend, x1, y1, x2, y2);
            if (thick) SDL_RenderDrawLine(rend, x1 + 1, y1, x2 + 1, y2);
        }
    };
    draw(trail1, 120.0f, false);
    draw(trail2, 255.0f, true);
}

void Visuals::drLines(Vec2 cent, ObjState m1, ObjState m2){
    Vec2 rec1 = rec(m1);
    Vec2 rec2 = rec(m2);
    float x0 = (float)cent.a1,             y0 = (float)cent.a2;
    float x1 = (float)(cent.a1 + rec1.a1), y1 = (float)(cent.a2 + rec1.a2);
    float x2 = (float)(x1 + rec2.a1),      y2 = (float)(y1 + rec2.a2);

    // sombra suave
    SDL_SetRenderDrawColor(rend, 0, 0, 0, 70);
    thickLine(rend, x0 + 3, y0 + 3, x1 + 3, y1 + 3, 1);
    thickLine(rend, x1 + 3, y1 + 3, x2 + 3, y2 + 3, 1);

    SDL_SetRenderDrawColor(rend, COL_ROD.r, COL_ROD.g, COL_ROD.b, 255);
    thickLine(rend, x0, y0, x1, y1, 1);
    thickLine(rend, x1, y1, x2, y2, 1);

    // pivote
    SDL_SetRenderDrawColor(rend, 70, 76, 100, 255);
    drDisc(rend, (int)x0, (int)y0, 8);
    SDL_SetRenderDrawColor(rend, 225, 230, 245, 255);
    drDisc(rend, (int)x0, (int)y0, 5);
    SDL_SetRenderDrawColor(rend, 40, 44, 64, 255);
    drDisc(rend, (int)x0, (int)y0, 2);
}

void Visuals::ball(int cx, int cy, int r, int colorIdx){
    int key = r * 4 + colorIdx;
    auto it = sprites.find(key);
    if (it == sprites.end())
        it = sprites.insert({key, makeBall(rend, r, COLORS[colorIdx])}).first;
    const Sprite& sp = it->second;
    if (!sp.tex) return;
    SDL_Rect dst = { cx - sp.half, cy - sp.half, 2*sp.half + 1, 2*sp.half + 1 };
    SDL_RenderCopy(rend, sp.tex, nullptr, &dst);
}

void Visuals::drMass1(ObjState m, Vec2 cent){
    Vec2 r = rec(m);
    ball((int)(cent.a1 + r.a1), (int)(cent.a2 + r.a2), (int)massRadius(m), 0);
}

void Visuals::drMass2(ObjState m1, ObjState m2, Vec2 cent){
    Vec2 r1 = rec(m1);
    Vec2 r2 = rec(m2);
    ball((int)(cent.a1 + r1.a1 + r2.a1), (int)(cent.a2 + r1.a2 + r2.a2), (int)massRadius(m2), 1);
}

void Visuals::drInfo(ObjState m1, ObjState m2){
    int pw = (w - 45) / 2;
    int ph = 116;
    int py = h - ph - 14;
    drPanel(rend, atlas, 15,      py, pw, ph, "MASA 1", COLORS[0], m1);
    drPanel(rend, atlas, 30 + pw, py, pw, ph, "MASA 2", COLORS[1], m2);
}
