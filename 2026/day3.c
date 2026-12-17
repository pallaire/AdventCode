#include "plib.h"

int main(int /*argc*/, char** /*argv*/) {
  u64 start = pchronoGetMicroSeconds();

//   PFile* pfile = pfileReadAll("data/day03_test02.txt");
  PFile* pfile = pfileReadAll("data/day03.txt");


  if(pfile) {
    u64 res1 = 0;
    u64 res2 = 0;

    i32 w = 0;
    i32 h;

    // find the width of the first line
    while(pfile->data[w] != '\n') {
        w++;
    }

    // the map is square
    h = w; 

    u16* trees = calloc(w*h, sizeof(u16));
    u16 count = 0;

    for(i32 y = 0; y < h; y++){
        for(i32 x = 0; x < w; x++) {
            const char c = pfile->data[(y*(w+1))+x];
            if(c == '#') {
                trees[count++] = (y<<8)|x;
            }
        }
    }

    for(int s = 0; s < count-1; s++) {
        // take the first corner of a square
        u16 c1 = trees[s];
        u8 c1x = c1 & 0xff;
        u8 c1y = (c1>>8) & 0xff;

        for(int n = s+1; n < count; n++){
            u16 c2 = trees[n];
            u8 c2x = c2 & 0xff;
            u8 c2y = (c2>>8) & 0xff;

            // search from left to right
            if(c2x < c1x) {
                continue;
            }
        
            u8 dx = c2x - c1x;
            u8 dy = c2y - c1y;

            i32 c3x = c2x - dy;
            i32 c3y = c2y + dx;

            if(c3y >= h) {
                continue;
            }

            i32 c4x = c3x - dx;
            i32 c4y = c3y - dy;

            if(c4x < 0) {
                break;
            }

            if(pfile->data[(c3y*(w+1)) + c3x] != '#') {
                continue;
            }

            if(pfile->data[(c4y*(w+1)) + c4x] != '#') {
                continue;
            }

            if(dx==0 || dy==0) {
                //straight square
                //count only in a single direction
                if(c1x<c3x && c1y<c3y) {
                    res1++;
                    res2++;
                }
            } else {
                res2++;
            }
        }
    }

    pchronoPrint(pchronoGetMicroSeconds()-start, "Total");
    printf("problem 1 : %lld\n", res1);
    printf("problem 2 : %lld\n", res2);

    free(trees);
    pfileFree(pfile);
  }

  return 0;
}

