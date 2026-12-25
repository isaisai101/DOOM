#include "doom.h"

void I_CheckEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT)   
            closewindow = true;
    }
}

void I_ReadInput(ticcmd_t *cmd) {
    *cmd = (ticcmd_t){0};
    const bool *keys = SDL_GetKeyboardState(NULL);

    if (keys[SDL_SCANCODE_W]) cmd->forward += 1;
    if (keys[SDL_SCANCODE_S]) cmd->forward += -1;
    if (keys[SDL_SCANCODE_D]) cmd->side += 1;
    if (keys[SDL_SCANCODE_A]) cmd->side += -1;
    if (keys[SDL_SCANCODE_LEFT]) cmd->turn = 1;
    if (keys[SDL_SCANCODE_RIGHT]) cmd->turn = -1;
}

void I_Error(const char *msg) {
    fprintf(stderr, "Error: %s\n", msg);
    exit(1);                               
}