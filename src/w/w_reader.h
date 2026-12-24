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

enum { ML_LABEL, ML_THINGS, ML_LINEDEFS, ML_SIDEDEFS, ML_VERTEXES };

int W_Open(const char *filename);
void W_Close();
int W_FindLump(const char *name);
int W_LumpLength(int lump);
int W_ReadLump(int lump, int cntb, void *dest);
void W_PrintLumps();