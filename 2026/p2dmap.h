#ifndef __P2DMAP__
#define __P2DMAP__

#include "ptypes.h"

typedef struct {
    char* data;
    char** map;
    i64 w;
    i64 h;
    i64 wMemWidth;
    bool _freeMemoryRequired;
} P2D;

P2D* p2dAlloc(char* data, u64 size, char bufferchar);
void p2dFree(P2D* p2d);

i64 p2dGetWidth(P2D* p2d);
i64 p2dGetHeight(P2D* p2d);
char p2dGet(P2D* p2d, i64 x, i64 y);
void p2dSet(P2D* p2d, i64 x, i64 y, char c);
void p2dPrint(P2D* p2d);


#endif
