#include "doom.h"

void I_CheckEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT)   
            closewindow = true;
    }
}

void I_Error(const char *msg) {
    fprintf(stderr, "Error: %s\n", msg);
    exit(1);                               
}