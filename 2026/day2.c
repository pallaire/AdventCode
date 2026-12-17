#include "plib.h"

int main(int /*argc*/, char** /*argv*/) {
  u64 start = pchronoGetMicroSeconds();

  // PFile* pfile = pfileReadAll("data/day02_test01.txt");
  // PFile* pfile = pfileReadAll("data/day02_test02.txt");
  // PFile* pfile = pfileReadAll("data/day02_test03.txt");
  // PFile* pfile = pfileReadAll("data/day02_test04.txt");
  // PFile* pfile = pfileReadAll("data/day02_test05.txt");
  PFile* pfile = pfileReadAll("data/day02.txt");


  if(pfile) {
    u64 res1 = 0;
    u64 res2 = 0;

    // Always starts at 'r'
    u32 p = 0;
    u32 d;

    u32 decode[256];
    decode['r'] = 0;
    decode['o'] = 1;
    decode['y'] = 2;
    decode['g'] = 3;
    decode['b'] = 4;
    decode['v'] = 5;
    const c8 maxd = 6;

    u32 counts[6] = {0};


    for(u32 i = 0; i < pfile->size; i++) {
      d = decode[(u32)pfile->data[i]];
      
      counts[d]++; // will be used in part 2
      
      if(d == p) {
        res1 += 6;
      } else {
        res1 += (d + maxd - p) % maxd;
      }      
      p = d;
    }


    // Part 2; Longest distance
    // 1. Do all the reds
    // 2. Find the furthest color
    // 3. Do all the colors found on #2
    // 4. Goto #2
    p = 0;
    while(true) {
      // jump over itself
      if(counts[p] > 0) {
        res2 += 6 * counts[p];
        counts[p] = 0;
      }

      // find the next destination
      d = p;

      // check the 5 other potential destination
      for(u32 i = 5; i > 0; i--) {
        u32 work = (p + maxd + i) % maxd;
        if(counts[work] > 0) {
          counts[work]--; // we just stepped on the first one
          res2 += i;
          d = work;
          break;
        }
      }

      if(d == p) {
        break;
      }
      p = d;
    }

    pchronoPrint(pchronoGetMicroSeconds()-start, "Total");
    printf("problem 1 : %lld\n", res1);
    printf("problem 2 : %lld\n", res2);

    pfileFree(pfile);
  }

  return 0;
}

