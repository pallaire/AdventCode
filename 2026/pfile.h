#ifndef __PFILE__
#define __PFILE__

#include "plib.h"

typedef struct {
  u32 size;
  c8* data;
  c8** lines;
  u32 linesCount;
} PFile;

PFile* pfileReadAll(const char* path);
void pfileFree(PFile* file);
void pfileFixLinesAtChar(PFile* pfile, char separator);

#endif //__PFILE__

