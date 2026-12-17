#ifndef __PMAP__
#define __PMAP__

#include "ptypes.h"

#define PMAP_HASH_LENGTH    256
#define PMAP_KEY_LENGTH     32
#define PMAP_MAX_COLLISION  16

typedef struct {
    char key[PMAP_KEY_LENGTH];
    u64 value;
} PMapKeyValue;

typedef struct {
    PMapKeyValue map[PMAP_HASH_LENGTH][PMAP_MAX_COLLISION];
    u32 mapCountPerHash[PMAP_HASH_LENGTH];
    u32 size;
} PMap;

PMap* pmapAlloc();
void pmapFree(PMap* pmap);

void pmapSet(PMap* pmap, const char* newkey, u64 newvalue);
u64* pmapGet(PMap* pmap, const char* key);
void pmapDelete(PMap* pmap, const char* key);
bool pmapContains(PMap* pmap, const char* key);

void pmapDebugPrint(PMap* pmap);

#endif //__PMAP__
