#include "plib.h"
#include <string.h>

#define DELTA 1
#define BETWEEN 2

#define VALID 0
#define DONE 1

typedef struct {
    char id1[7];
    char id2[7];
    int dx;
    int dy;
    int type;
    int status;
} Rule;

typedef struct {
    char id[7];
    int x;
    int y;
    Rule rules[4];
    int rulesCount;
    bool hasPosition;
} Location;


// Pre alloc all the locations
Location allLocs[920] = {0};
int allLocsCount = 0;

Location* locationGetOrCreate(PMap* pmap, const char* name) {
    // I need to dereference here because the get returns
    // a pointer to the value ... our value is a pointer
    // we we have a pointer to a pointer. So we need to dereference 
    // once to have our pointer. 
    u64* v = pmapGet(pmap, name);
    Location* res = v ? (Location*)*v : NULL;

    if(res == NULL) {
        res = &allLocs[allLocsCount++];
        strcpy(res->id, name);
        pmapSet(pmap, name, (u64)res);
    }
    return res;
}

void addAtRule(Location* loc, const char* c) {
    int work = 0;
    while(true) {
        if(*c == 0) {
            loc->y = work;
            loc->hasPosition = true;
            return;
        } else if(*c == ',') {
            loc->x = work;
            work = 0;
        } else {
            work *= 10;
            work += *c - '0';
        }
        c++;
    }
}

Rule* addBetweenRule(Location* loc, const char* c) {
    if(loc->rulesCount >= 4) {
        printf("ERROR too many rules");
        return NULL;
    }

    Rule* r = &loc->rules[loc->rulesCount++];
    r->type = BETWEEN;
    char* dest = r->id1;

    while(true) {
        if(*c == ' ') {
            c += 5;
            *dest = 0;
            dest = r->id2;
        } else if(*c == 0) {
            *dest = 0;
            return r;
        } else {
            *dest = *c;
            dest++;
            c++;
        }
    }
}

Rule* addDeltaRule(Location* loc, const char* c) {
    if(loc->rulesCount >= 4) {
        printf("ERROR too many rules");
        return NULL;
    }

    Rule* r = &loc->rules[loc->rulesCount++];
    r->type = DELTA;
    char* dest = r->id1;
    int sign = 1;
    int work = 0;

    while(true) {
        if(*c == '-') {
            sign = -1;
        } else if(*c == '+') {
            sign = 1;
        } else if(*c == ',') {
            r->dx = sign*work;
            work = 0;
        } else if(*c == ' ') {
            r->dy = sign*work;
            c += 6;
            break;
        } else {
            work *= 10;
            work += *c - '0';
        }
        c++;
    }

    while(true) {
        if(*c == 0) {
            *dest = 0;
            return r;
        } else {
            *dest = *c;
            dest++;
            c++;
        }
    }
}

static inline void printIndent(int indent) {
    for(int i = 0; i < indent; i++) {
        printf("    ");
    }
}

void printLoc(Location* l, int indent) {
    printIndent(indent);
    if(l->hasPosition) {
        printf("%s at %d,%d\n", l->id, l->x, l->y);
    } else {
        printf("%s at ??????????\n", l->id);
    }

    if(l->rulesCount == 0) {
        printf("    No rules\n");
    } else {
        for(int j = 0; j < l->rulesCount; j++) {
            printIndent(indent);

            Rule* r = &l->rules[j];
            if(r->status == DONE) {
                printf("    ✅");
            } else {
                printf("    ❌");
            }

            if(r->type == DELTA) {
                printf(" Delta of %s --> %d,%d\n", r->id1, r->dx, r->dy);
            } else {
                printf(" Between  %s --> x <-- %s\n", r->id1, r->id2);
            }
        }
    }
    printf("\n");
}

void printallLocs() {
    for(int i = 0; i < allLocsCount; i++) {
        Location* l = &allLocs[i];
        printLoc(l, 0);
    }

}

void printWalk(PMap* map, Location* l, int indent) {
    printLoc(l, indent);

    for(int i = 0; i < l->rulesCount; i++) {
        Rule* r = &l->rules[i];
        if(r->type == DELTA) {
            printLoc(locationGetOrCreate(map, r->id1), indent+1);
        } else {
            printLoc(locationGetOrCreate(map, r->id1), indent+1);
            printLoc(locationGetOrCreate(map, r->id2), indent+1);
        }
    }
}



int main(int /*argc*/, char** /*argv*/) {
    u64 start = pchronoGetMicroSeconds();

    // PFile* pfile = pfileReadAll("data/day07_test01.txt");
    // PFile* pfile = pfileReadAll("data/day07_test02.txt");
    PFile* pfile = pfileReadAll("data/day07.txt");
    
    // Split the file per line
    pfileFixLinesAtChar(pfile, '\n');

    if (pfile) {
        // u64 res1 = 0;
        // u64 res2 = 0;

        PMap* pmap = pmapAlloc();

        // Initial Parsing
        for(u32 l = 0; l < pfile->linesCount; l++) {
            const char* aline = pfile->lines[l];


            // Find the first id
            const char* split = strchr(aline, ' ');
            char name[7];
            strncpy(name, aline, split-aline);
            name[split-aline] = 0;

            Location* loc = locationGetOrCreate(pmap, name);

            aline = split + 4;

            if(aline[0] == 'a') {
                // AT fixed position
                addAtRule(loc, aline+3); // +3 skip to the number
            } else if(aline[0] == 'b') {
                // Between 2 other IDs
                Rule* r = addBetweenRule(loc, aline+8); // +8 get to the first name
                locationGetOrCreate(pmap, r->id1);
                locationGetOrCreate(pmap, r->id2);
            } else {
                // Delta of an ID
                Rule* r = addDeltaRule(loc, aline);
                locationGetOrCreate(pmap, r->id1);
            }
        }

        // Try to resolve as many locations as possible;
        int modified = 1;
        while(modified > 0) {
            modified = 0;

            for(int i = 0; i < allLocsCount; i++){
                Location* l = &allLocs[i];

                for(int j = 0; j < l->rulesCount; j++) {
                    Rule* r = &l->rules[j];

                    if(r->status == DONE) {
                        continue;
                    }

                    if(r->type == DELTA) {
                        Location* source = locationGetOrCreate(pmap, r->id1);
                        if(l->hasPosition && !source->hasPosition) {
                            source->x = l->x + (-1*r->dx);
                            source->y = l->y + (-1*r->dy);
                            source->hasPosition = true;
                            modified++;
                            r->status = DONE;
                        } else if(!l->hasPosition && source->hasPosition) {
                            l->x = source->x + r->dx;
                            l->y = source->y + r->dy;
                            l->hasPosition = true;
                            modified++;
                            r->status = DONE;
                        }
                    } else {
                        // BETWEEN
                        Location* a = locationGetOrCreate(pmap, r->id1);
                        Location* b = locationGetOrCreate(pmap, r->id2);

                        if(!l->hasPosition) {
                            if(a->hasPosition && b->hasPosition) {
                                l->x = (a->x + b->x) / 2;
                                l->y = (a->y + b->y) / 2;
                                l->hasPosition = true;
                                modified++;
                                r->status = DONE;

                            }
                        } else {
                            if(!a->hasPosition && b->hasPosition) {
                                a->x = l->x + (l->x - b->x);
                                a->y = l->y + (l->y - b->y);
                                a->hasPosition = true;
                                modified++;
                                r->status = DONE;
                        } else if(a->hasPosition && !b->hasPosition) {
                                b->x = l->x + (l->x - a->x);
                                b->y = l->y + (l->y - a->y);
                                b->hasPosition = true;
                                modified++;
                                r->status = DONE;
                            }
                        }
                    }
                }
            }
        }

        // printallLocs();
        
        // Start from X and check the whole tree
        Location* X = locationGetOrCreate(pmap, "X");
        printWalk(pmap, X, 0);



        pchronoPrint(pchronoGetMicroSeconds() - start, "Total");

        Location* shovel = locationGetOrCreate(pmap, "SHOVEL");
        printf("problem 1 : SHOVEL location : %d,%d\n", shovel->x, shovel->y);
        // printf("problem 1 : %ld\n", res1);
        // printf("problem 2 : %ld\n", res2);

        pfileFree(pfile);


        // free the element cleanly here
        printf("IMPLEMENT CLEANUP\n");
        pmapFree(pmap);
    }

    return 0;
}

