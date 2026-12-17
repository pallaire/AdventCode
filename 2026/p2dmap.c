#include "plib.h"

P2D* p2dAlloc(char* rawdata, u64 size, char bufferchar) {
    P2D* p2d = (P2D*)calloc(1, sizeof(P2D));
    p2d->data = rawdata;

    // find width
    for(u64 i = 0; i < size; i++) {
        if(p2d->data[i] == '\n') {
            p2d->wMemWidth = i+1;
            p2d->w = i;
            break;
        }
    }

    // find height
    p2d->h = (size+1) / p2d->wMemWidth; // +1 for the last row that doesn't have a \n

    if(bufferchar != 0) {
        i64 originalMemWidth = p2d->wMemWidth;
        p2d->w += 2;
        p2d->h += 2;
        p2d->wMemWidth = p2d->w; // no need to keep the \n

        p2d->data = (char*)malloc(p2d->h * p2d->wMemWidth);
        p2d->_freeMemoryRequired = true;

        // Top and bottom rows of buffer chars
        for(i64 x = 0; x < p2d->w; x++) {
            p2d->data[x] = bufferchar;
            p2d->data[((p2d->h-1)*p2d->wMemWidth) + x] = bufferchar;
        }

        // Left and right columns of buffers chars
        for(i64 y = 0; y < p2d->h; y++) {
            p2d->data[y*p2d->wMemWidth] = bufferchar;
            p2d->data[(y* p2d->wMemWidth) + (p2d->w-1)] = bufferchar;
        }

        // Copy the middle
        for(i64 y = 0; y < p2d->h-2; y++) {
            for(i64 x = 0; x < p2d->w-2; x++) {
                p2d->data[((y+1)*p2d->wMemWidth) + (x+1)] = rawdata[(y*originalMemWidth) + x];
            }
        }
    }

    // Now create the map
    p2d->map = malloc(p2d->h*sizeof(char*));
    for(i64 y = 0; y < p2d->h; y++) {
        p2d->map[y] = p2d->data + (y * p2d->wMemWidth);
    }

    return p2d;
}

void p2dFree(P2D* p2d) {
    if(p2d == NULL) {
        return;
    }

    if(p2d->_freeMemoryRequired) {
        free(p2d->data);
    }

    free(p2d->map);
    free(p2d);
}

i64 p2dGetWidth(P2D* p2d) {
    return p2d->w;
}

i64 p2dGetHeight(P2D* p2d) {
    return p2d->h;
}

char p2dGet(P2D* p2d, i64 x, i64 y) {
    return p2d->map[y][x];
}

void p2dSet(P2D* p2d, i64 x, i64 y, char c) {
    p2d->map[y][x] = c;
}

void p2dPrint(P2D* p2d) {
    for(i64 y = 0; y < p2d->h; y++) {
        for(i64 x = 0; x < p2d->w; x++) {
            printf("%c", p2d->map[y][x]);
        }        
        printf("\n");
    }
    printf("Width: %lld\n", p2d->w);
    printf("Height: %lld\n", p2d->h);
}

