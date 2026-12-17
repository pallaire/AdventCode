#include "plib.h"

#define MAXID 1000

int main(int /*argc*/, char** /*argv*/) {
  u64 start = pchronoGetMicroSeconds();

  //PFile* pfile = pfileReadAll("data/day01_test01.txt");
  PFile* pfile = pfileReadAll("data/day01.txt");

  if(pfile) {


    u16 counts[MAXID] = {0};
    u16 work = 0;
    bool inID = false;

    for(u32 i = 0; i < pfile->size; i++) {
      const char c = pfile->data[i];
      if(c == '\n') {
        counts[work]++;
        work = 0;
        inID = false;
      } else {
        work *= 10;
        work += c - '0';
        inID = true;
      }
    }

    // last number to use ??? 
    if(inID) {
      counts[work]++;
    }

    u16 maxIDs[3] = {0};
    u16 maxCounts[3] = {0};
    u16 minIDs[3] = {0};
    u16 minCounts[3];
    minCounts[0] = minCounts[1] = minCounts[2] = 10000;

    for(u32 id = 0; id < MAXID; id++) {
      const u16 c = counts[id];
      if(c > maxCounts[0]) {
        if(c > maxCounts[2]) {
          // new max 
          maxIDs[0] = maxIDs[1];
          maxIDs[1] = maxIDs[2];
          maxIDs[2] = id;
          maxCounts[0] = maxCounts[1];
          maxCounts[1] = maxCounts[2];
          maxCounts[2] = c;
        } else if(c > maxCounts[1]) {
          maxIDs[0] = maxIDs[1];
          maxIDs[1] = id;
          maxCounts[0] = maxCounts[1];
          maxCounts[1] = c;
        } else {
          maxIDs[0] = id;
          maxCounts[0] = c;
        }
      }

      if(c > 0 && c < minCounts[2]) {
        if(c < minCounts[0]) {
          // new min 
          minIDs[2] = minIDs[1];
          minIDs[1] = minIDs[0];
          minIDs[0] = id;
          minCounts[2] = minCounts[1];
          minCounts[1] = minCounts[0];
          minCounts[0] = c;
        } else if(c < minCounts[1]) {
          minIDs[2] = minIDs[1];
          minIDs[1] = id;
          minCounts[2] = minCounts[1];
          minCounts[1] = c;
        } else {
          minIDs[2] = id;
          minCounts[2] = c;
        }
      }
    }

    u64 res1 = maxIDs[0] * maxIDs[1] * maxIDs[2];
    u64 res2 = minIDs[0] * minIDs[1] * minIDs[2];

    pchronoPrint(pchronoGetMicroSeconds()-start, "Total");
    printf("problem 1 : %lld\n", res1);
    printf("problem 2 : %lld\n", res2);
  }

  pfileFree(pfile);
  return 0;
}
