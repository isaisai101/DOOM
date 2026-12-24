#include "doom.h"

#define WAD_PATH "DOOM1.WAD"
static char *map_name = "E1M1";

int main(int argc, char *argv[]) {
    I_InitGraphics();
    if (!W_Open(WAD_PATH)) return 1;
    if (!P_SetupLevel(map_name)) return 2;
    AM_Init();

    while (!closewindow) {
        I_CheckEvents();
        I_StartFrame();
        
        // AM_DrawMap();
        R_Update();

        I_FinishFrame();
    }

    W_Close();
    I_ShutdownGraphics();
    return 0;
}