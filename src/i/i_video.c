#include "doom.h"

static SDL_Window *window;
bool closewindow = false;
static SDL_Renderer *renderer;
static SDL_Texture *texture;

color_t screen[SCREEN_WIDTH * SCREEN_HEIGHT];

void I_InitGraphics() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_CreateWindowAndRenderer("doom", 1920, 1080, SDL_WINDOW_RESIZABLE, &window, &renderer);
    SDL_SetRenderLogicalPresentation(renderer, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    closewindow = false;

    texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGB24,
                            SDL_TEXTUREACCESS_STREAMING,
                            SCREEN_WIDTH, SCREEN_HEIGHT);
}

void I_ShutdownGraphics(void) {
    closewindow = false;
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void I_SetColor(color_t col) {
    SDL_SetRenderDrawColor(renderer, col.r, col.g, col.b, 255);
}

void I_DrawPoint(float x, float y) {
    float size = 10;
    SDL_FRect r = { x - size / 2, y - size / 2, size, size };
    SDL_RenderFillRect(renderer, &r);
}

void I_DrawLine(float x1, float y1, float x2, float y2) {
    SDL_RenderLine(renderer, x1, y1, x2, y2);
}

void I_FillScreen() {
    SDL_UpdateTexture(texture, NULL, screen, SCREEN_WIDTH * sizeof(color_t));
    SDL_RenderTexture(renderer, texture, NULL, NULL);
}

void I_StartFrame() {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); 
    SDL_RenderClear(renderer); 
}

void I_FinishFrame() {
    I_FillScreen();
    SDL_RenderPresent(renderer);
}
