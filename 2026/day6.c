#include "plib.h"

static inline u16 findCommonExceptCurrent(const u16* a, const u16* b, u16 current)
{
    u16 n = a[0];
    u16 m = b[0];

    for (u16 i = 1; i <= n; i++) {
        for (u16 j = 1; j <= m; j++) {
            if (a[i]!=current && a[i] == b[j]) {
                return a[i];
            }
        }
    }
    return -1; // No common number
}

int main(int /*argc*/, char** /*argv*/) {
    u64 start = pchronoGetMicroSeconds();

    // PFile* pfile = pfileReadAll("data/day06_test01.txt");
    // PFile* pfile = pfileReadAll("data/day06_test02.txt");
    PFile* pfile = pfileReadAll("data/day06.txt");

    if (pfile) {
        u64 res1 = 0;
        //u64 res2 = 0;

        // Parse the data
        u16 source = 0;
        u16 work = 0;
        u16 count;

        u16 mapping[2200*5] = {0};

        for(u32 i = 0; i < pfile->size; i++) {
            const char c = pfile->data[i];

            if(c == '-') {
                source = work;
                work = 0;
            } else if (c == ',' || c == '\n' || i == pfile->size-1) {
                if(i == pfile->size-1) {
                    // last char ... finish the last number
                    work *= 10;
                    work += c - '0';
                }

                bool found = false;
                count = mapping[source*5];
                for(u16 t = 0; t < count; t++) {
                    if(mapping[(source*5)+t+1] == work) {
                        found = true;
                        break;
                    }
                }
                if(!found) {
                    mapping[source*5]++;
                    count = mapping[source*5];
                    mapping[(source*5)+count] = work;
                }

                // add the reverse connection
                found = false;
                count = mapping[work*5];
                for(u16 t = 0; t < count; t++) {
                    if(mapping[(work*5)+t+1] == source) {
                        found = true;
                        break;
                    }
                }
                if(!found) {
                    mapping[work*5]++;
                    count = mapping[work*5];
                    mapping[(work*5)+count] = source;
                }
                work = 0;
            } else {
                work *= 10;
                work += c - '0';
            }
        }

        // Find a corner
        u16 c1 = 0;
        for(int i = 0; i < 2048; i ++) {
            u16 count = mapping[i*5];
            if(count == 2) {
                c1 = i;
                break;
            }
        }

// 01--02--03--04--05
// |   |   |   |   |
// 06--07--08--09--10
// |   |   |   |   |
// 11--12--13--14--15
// |   |   |   |   |
// 16--17--18--19--20
// |   |   |   |   |
// 21--22--23--24--25


        // Now we need to stop in diagonal for (steps/2)+1
        u16 diagonal[41] = {0};
        u16 dcount = 0;
        u16 prev1 = c1; 
        u16 prev2 = c1;

        u16 current  = c1;
        diagonal[0] = c1;
        dcount = 1;

        //for(u16 ds = 0; ds < steps/2; ds++) {
        while(true) {
            u16 currentCount = mapping[(current*5)];
            u16 dest1; 
            u16 dest2;
            u16 destFound = 0; 

            if(current!=c1 && currentCount == 2) {
                // done found the other corner
                break;
            }

            // Check all the connections of the current node
            for(u16 c = 1; c <= currentCount; c++) {
                u16 work = mapping[(current*5)+c];

                if(work == prev1 || work == prev2) {
                    continue;
                }

                if(destFound == 0) {
                    // first direction found
                    dest1 = work;
                    destFound++;
                } else {
                    // second direction found
                    dest2 = work;
                    current = findCommonExceptCurrent(&mapping[dest1*5], &mapping[dest2*5], current);
                    diagonal[dcount++] = current;

                    prev1 = dest1;
                    prev2 = dest2;
                    break;
                }
            }
        }

        res1 = diagonal[dcount/2];


        // Now we need to set the all the elements on a grid
        // We start from a corner at 0,0 and we give arbitrary positions
        // Once we are done we can check the translation and rotation
        u16 grid[41*41] = {0};
        u16 set[2500] = {0};

        // Follow both side of the corner by jumping only to 3 connections nodes
        // until the next corner; We set IDs on the grid
        current = c1;
        u16 prev = c1;
        bool found = false;

        u16 x = 0;
        grid[x++] = c1;
        set[c1] = 1;

        while(!found) {    
            for(u16 s = 1; s <= 3; s++) {
                u16 dest = mapping[(current*5) + s];
                u16 destCount = mapping[(dest*5)];

                if(dest == prev) {
                    continue;
                }

                if(destCount == 2) {
                    grid[x++] = dest;
                    set[dest] = 1;
                    current = dest;
                    found = true;
                    break;
                } else if(destCount == 3) {
                    grid[x++] = dest;
                    set[dest] = 1;
                    prev = current;
                    current = dest;
                    break;
                }
            }
        }

// 01--02--03--04--05
// |   |   |   |   |
// 06--07--08--09--10
// |   |   |   |   |
// 11--12--13--14--15
// |   |   |   |   |
// 16--17--18--19--20
// |   |   |   |   |
// 21--22--23--24--25

        // Now we start at the first line and one by one we check
        // the only connection without a position and we set it below
        // then we move to the second line ... 
        u16 w = x;
        u16 h = x;
        u16 pos123[4];

        for(u16 y = 0; y < h-1; y++) {
            u16 pos = y * w;
            for(u16 x = 0; x < w; x++) {
                u16 current = grid[pos];
                u16 currentCount = mapping[current*5];
                for(u16 c = 1; c <= currentCount; c++) {
                    u16 dest = mapping[(current*5)+c];
                    if(set[dest] == 0) {
                        switch(dest) {
                            case 1:
                            case 2: 
                            case 3: 
                                pos123[dest] = pos;
                                break;
                            case 2026:
                                pos123[0] = pos;
                        }

                        grid[pos+w] = dest; // the element goes 1 line below
                        set[dest] = 1; 
                        break;
                    }
                }
                pos++;
            }
        }


        // Take the position of ID 1, and find the delta x,y to set it at 47x30
        // Then check ID 2 & 3 with the same detla to see if they are all at their 
        // expected postion. If yes then we have the positon of ID 2026. If not we 
        // rotate the grid by 90 degree. 
        i32 dx = 0;
        i32 dy = 0;
        i32 xs[4];
        i32 ys[4];
        for(int r = 0; r < 4; r++) {
            for(int i = 1; i <= 4; i++) {
                int j = i % 4;
                i32 x = pos123[j] % 41;
                i32 y = pos123[j] / 41;

                if(j == 1) {
                    dx = x - 47;
                    dy = y - 30;
                }

                xs[j] = x-dx;
                ys[j] = y-dy;

                // tranpose
                pos123[j] = x * w + (h - 1 - y);
            }

            if( xs[1]==47 && xs[2]==29 && xs[3]==56 &&
                ys[1]==30 && ys[2]==59 && ys[3]==35) {
                printf("problem 2 : %d,%d\n", xs[0], ys[0]);
                break;
            }
        }


        pchronoPrint(pchronoGetMicroSeconds() - start, "Total");
        printf("problem 1 : %lld\n", res1);
        //printf("problem 2 : %ld\n", res2);

        pfileFree(pfile);
    }

    return 0;
}
