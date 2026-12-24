#include "doom.h"

static FILE *wadfile;
static filelump_t *dir;
static size_t numlumps;

int W_Open(const char *filename) {
    wadfile = fopen(filename, "rb");
    if (!wadfile) goto fail;

    wadinfo_t hdr;
    if (fread(&hdr, sizeof hdr, 1, wadfile) != 1) goto fail;
    numlumps = hdr.numlumps;

    dir = mymalloc(numlumps * sizeof(filelump_t));
    if (!dir) goto fail;
    fseek(wadfile, hdr.infotableofs, SEEK_SET);
    if (fread(dir, sizeof(filelump_t), numlumps, wadfile) != numlumps) goto fail;

    return 1;

    fail:
    W_Close();

    return 0;
}

void W_Close() {
    numlumps = 0;
    free(dir); dir = NULL;
    if (wadfile) fclose(wadfile); 
    wadfile = NULL;
}

int W_FindLump(const char *name) {
    for (int i = 0; i < numlumps; i++)
        if (strncmp(dir[i].name, name, 8) == 0) return i;
    return -1;
}

int W_LumpLength(int lump) {
    return dir[lump].size;
}

int W_ReadLump(int lump, int cntb, void *dest) {
    fseek(wadfile, dir[lump].filepos, SEEK_SET);
    if (fread(dest, 1, cntb, wadfile) != cntb) return 0;
    return 1;
}

void W_PrintLumps() {
    for (int i = 0; i < numlumps; i++)
        printf("%.8s\n", dir[i].name);
    printf("\n");
}
