#include "doom.h"

void* mymalloc(size_t size) {
    void *p = malloc(size);
    if (!p) I_Error("out of memory");
    return p;
}