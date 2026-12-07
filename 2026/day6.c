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
        u64 res2 = 0;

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
                
                if(source == 25 || work == 25) {
                    printf(".");                                                                                                         printf(".");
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

        for(int y = 0; y < 26; y++) {
            u16 count = mapping[y*5];
            printf("% 3d  %d  - ", y, count);
            for(int x = 1; x <= count; x++) {
                printf("%d, ", mapping[(y*5)+x]);
            }
            printf("\n");
        }

        // Find a corner
        u16 c1 = 0;
        for(int i = 0; i < 2048; i ++) {
            u16 count = mapping[i*5];
            if(count == 2) {
                c1 = i;
                break;
            }
            // printf("%d  : ", count);
            // for(int j = 0; j < count; j++) {
            //     printf("%d, ", mapping[(i*5)+j+1]);
            // }
            // printf("\n");
        }

        // Follow both side of the corner by jumping only to 3 connections nodes
        // until the next corner; 
        u16 prev = c1;
        u16 current = c1; //mapping[(c1*5)+1];
        u16 steps = 0;
        bool found = false;

        while(!found) {    
            for(u16 s = 1; s <= 3; s++) {
                u16 dest = mapping[(current*5) + s];
                u16 destCount = mapping[(dest*5)];

                if(dest == prev) {
                    continue;
                }

                if(destCount == 2) {
                    steps++;
                    current = dest;
                    found = true;
                    break;
                } else if(destCount == 3) {
                    steps++;
                    prev = current;
                    current = dest;
                    break;
                }
            }
        }

        steps++; // we made X steps, so +1 for the number of elements

        printf("Square Side lenght: %d\n", steps);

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
        u16 prev1 = c1; 
        u16 prev2 = c1;
        u16 dstep = 0;
        current  = c1;

        for(u16 ds = 0; ds < steps/2; ds++) {
            u16 currentCount = mapping[(current*5)];
            u16 dest1; 
            u16 dest2;
            u16 destFound = 0; 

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

                    prev1 = dest1;
                    prev2 = dest2;
                    break;
                }
            }
        }

        res1 = current;




        pchronoPrint(pchronoGetMicroSeconds() - start, "Total");
        printf("problem 1 : %ld\n", res1);
        printf("problem 2 : %ld\n", res2);

        pfileFree(pfile);
    }

    return 0;
}
