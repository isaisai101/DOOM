#pragma once

#include "doom.h"

typedef struct {
    char id[4]; // IWAD or PWAD
    int32_t numlumps;
    int32_t infotableofs;
} wadinfo_t;

typedef struct {
    int32_t filepos;
    int32_t size;
    char name[8];
} filelump_t;

enum {
    ML_LABEL,      // 0
    ML_THINGS,     // 1
    ML_LINEDEFS,   // 2
    ML_SIDEDEFS,   // 3
    ML_VERTEXES,   // 4
    ML_SEGS,       // 5
    ML_SSECTORS,   // 6
    ML_NODES,      // 7
    ML_SECTORS     // 8
};

int W_Open(const char *filename);
void W_Close();
int W_FindLump(const char *name);
int W_LumpLength(int lump);
int W_ReadLump(int lump, int cntb, void *dest);
void W_PrintLumps();