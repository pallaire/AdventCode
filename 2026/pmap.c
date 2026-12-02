#include <string.h>
#include "pmap.h"

PMap* pmapAlloc() {
  PMap* pmap = (PMap*)calloc(1, sizeof(PMap));

#ifdef DEBUG
    printf("PMap new map, current allocation size is : %ld\n", sizeof(PMap));
#endif    

  return pmap;
}

void pmapFree(PMap* pmap) {
    if(pmap) {
        free(pmap);
    }
}

void pmapSet(PMap* pmap, const char* newkey, u64 newvalue) {
    if(pmap == NULL || newkey == NULL) {
        return;
    }

    u16 hash = hash64(newkey, strlen(newkey)) % PMAP_HASH_LENGTH;

    //printf("Set, key:%s  value:%lld   hash:%d    how many collisions:%d\n", newkey, newvalue, hash, pmap->mapCountPerHash[hash]);

    // do we have this key already? 
    for(u32 k = 0; k < pmap->mapCountPerHash[hash]; k++) {
        if(strcmp(pmap->map[hash][k].key, newkey) == 0) {
            // found it
            //printf("Set ... found it replacing\n");
            pmap->map[hash][k].value = newvalue;
            return;
        }
    }

#ifdef DEBUG
    if(pmap->mapCountPerHash[hash] == PMAP_MAX_COLLISION) {
        fprintf(stderr, "PMap error, PMAP_MAX_COLLISION overflow for new key %s with hash %d\n", newkey, hash);
        exit(EXIT_FAILURE); 
    }
#endif    

    strcpy(pmap->map[hash][pmap->mapCountPerHash[hash]].key, newkey);
    pmap->map[hash][pmap->mapCountPerHash[hash]].value = newvalue;
    pmap->mapCountPerHash[hash]++;
    printf("set %s with hash %d ... new count for this hash %d   count at 0 : %d\n", newkey, hash, pmap->mapCountPerHash[hash], pmap->mapCountPerHash[0]);
}


u64* pmapGet(PMap* pmap, const char* key) {
    if(pmap == NULL || key == NULL) {
        return NULL;
    }

    u16 hash = hash64(key, strlen(key)) % PMAP_HASH_LENGTH;

    // do we have this key already? 
    for(u32 k = 0; k < pmap->mapCountPerHash[hash]; k++) {
        if(strcmp(pmap->map[hash][k].key, key) == 0) {
            // found it
            return &pmap->map[hash][k].value;
        }
    }
    return NULL;
}


void pmapDelete(PMap* pmap, const char* key) {
    if(pmap == NULL || key == NULL) {
        return;
    }

    u16 hash = hash64(key, strlen(key)) % PMAP_HASH_LENGTH;

    // do we have this key already? 
    for(u32 k = 0; k < pmap->mapCountPerHash[hash]; k++) {
        if(strcmp(pmap->map[hash][k].key, key) == 0) {
            // found it

            // only swap element if not last element
            // bring the last element to fill the hole 
            if(k != (pmap->mapCountPerHash[hash]-1)) {
                strcpy(pmap->map[hash][k].key, pmap->map[hash][pmap->mapCountPerHash[hash]-1].key);
                pmap->map[hash][k].value = pmap->map[hash][pmap->mapCountPerHash[hash]-1].value;
            }

            // clean the last element
            pmap->map[hash][pmap->mapCountPerHash[hash]-1].key[0] = 0;
            pmap->map[hash][pmap->mapCountPerHash[hash]-1].value = 0;

            pmap->mapCountPerHash[hash]--;
            return;
        }
    }
}


bool pmapContains(PMap* pmap, const char* key) {
    if(pmap == NULL || key == NULL) {
        return false;
    }

    u16 hash = hash64(key, strlen(key)) % PMAP_HASH_LENGTH;

    // do we have this key already? 
    for(u32 k = 0; k < pmap->mapCountPerHash[hash]; k++) {
        if(strcmp(pmap->map[hash][k].key, key) == 0) {
            // found it
            return true;
        }
    }
    return false;
}

void pmapDebugPrint(PMap* pmap) {
    for(u32 h = 0; h < PMAP_HASH_LENGTH; h++) {
        for(u32 p = 0; p < pmap->mapCountPerHash[h]; p++) {
            printf("'%s':%ld   ", pmap->map[h][p].key, pmap->map[h][p].value);
        }
    }
    printf("\n");
}