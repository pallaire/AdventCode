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
        u16 diagonal[50] = {0};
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


        pchronoPrint(pchronoGetMicroSeconds() - start, "Total");
        printf("problem 1 : %ld\n", res1);
        printf("problem 2 : %ld\n", res2);

        pfileFree(pfile);
    }

    return 0;
}
