#include "doom.h"

player_t player;

static void addMomentum(float dx, float dy, float strength) {
    player.momx += dx * strength;
    player.momy += dy * strength;
}

void P_PlayerTick() {
    player.dir += player.cmd.turn * TURN_STEP;
    if (player.dir < 0) player.dir += 2 * PI;
    if (player.dir > 2 * PI) player.dir -= 2 * PI;

    float right = player.dir - PI / 2;
    addMomentum(cosf(player.dir), sinf(player.dir), player.cmd.forward * MOVE_FORWARD);
    addMomentum(cosf(right), sinf(right), player.cmd.side * MOVE_SIDE);

    player.x += player.momx;
    player.y += player.momy;
    player.momx *= FRICTION;
    player.momy *= FRICTION;
}