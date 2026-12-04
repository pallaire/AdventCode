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
    for(i32 y = 0; y < h-1; y++){
        for(i32 x = 0; x < w-1; x++) {
            const char c = pfile->data[(y*(w+1))+x];
            if(c == '#') {
                char* ptree = pfile->data + ((y*(w+1))+x);

                // Straight
                i32 maxdx = w-x-1;
                i32 maxdy = h-y-1;
                i32 delta = min(maxdx, maxdy);
                for(i32 d = 1; d <= delta; d++) {
                    // fast right
                    if(*(ptree+d) != '#') {
                        continue;
                    }

                    // below right
                    if(pfile->data[((y+d)*(w+1)) + (x+d)] != '#') {
                        continue;
                    }

                    // below
                    if(pfile->data[((y+d)*(w+1)) + x] != '#') {
                        continue;
                    }
    
                    res1++;
                    res2++;
                }


                // Rotated up --- always from left to right
                bool working = true;
                bool outofbound = false;
                i32 dx = 1; 
                i32 dy = 1;
                while(working) {
                    i32 p1x = x + dx;
                    i32 p1y = y - dy;

                    if(p1y < 0) {
                        working = false;
                        break;
                    }

                    if(p1x >= w || outofbound) {
                        dy++;
                        dx = 1;
                        outofbound = false;
                        continue;
                    } 

                    if(pfile->data[(p1y*(w+1)) + p1x] != '#') {
                        dx++;
                        continue;
                    }


                    i32 p2x = p1x + dy;
                    i32 p2y = p1y + dx;

                    if(p2x >= w || p2y >= h) {
                        // out of bound ... stop increasing dx
                        outofbound = true;
                        continue;
                    }

                    i32 p3x = p2x - dx;
                    i32 p3y = p2y + dy;

                    if(p3x < 0 || p3y >= h) {
                        // out of bound ... stop increasing dx
                        outofbound = true;
                        continue;
                    }
                    

                    if(pfile->data[(p2y*(w+1)) + p2x] != '#') {
                        dx++;
                        continue;
                    }

                    if(pfile->data[(p3y*(w+1)) + p3x] != '#') {
                        dx++;
                        continue;
                    }

                    res2++;
                    dx++;
                }
            }
        }
    }


    pchronoPrint(pchronoGetMicroSeconds()-start, "Total");
    printf("problem 1 : %ld\n", res1);
    printf("problem 2 : %ld\n", res2);

    pfileFree(pfile);
  }

  return 0;
}

