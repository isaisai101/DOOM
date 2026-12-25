#include "doom.h"

#define WAD_PATH "DOOM1.WAD"
static char *map_name = "E1M1";

#define TICK 1000 / 35

int main(int argc, char *argv[]) {
    I_InitGraphics();
    if (!W_Open(WAD_PATH)) return 1;
    if (!P_SetupLevel(map_name)) return 2;

    Uint64 next = SDL_GetTicks(); 

    while (!closewindow) {
        I_CheckEvents();
        I_ReadInput(&player.cmd);
        I_StartFrame();
        
        while (SDL_GetTicks() >= next) {
            P_Ticker();
            next += TICK;
        }
        R_Update();

        I_FinishFrame();
    }

    W_Close();
    I_ShutdownGraphics();
    return 0;
}