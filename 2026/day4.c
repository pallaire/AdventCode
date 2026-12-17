#include "plib.h"
#include <string.h>

u32 findMinPatternOfCode(char* code, u32 len) {
    char* pwork = malloc(len+1);

    // find the smallest pattern
    u32 pattern = 1;
    bool found;

    // We start from the smallest pattern to the longest
    // Pattern of 1 is the cheapest ... all the letter are the same
    // Pattern of 6 means all the 6 letter don't have a pattern smaller
    while(pattern <= len) {
        // recopy the word because we can modify it for the ?
        strcpy(pwork, code);
        const char* psub = pwork + pattern; 
        found = true;

        // Now test the pattern over the word
        while((psub-pwork) < len) {
            for(u32 p = 0; p < pattern; p++) {
                if(psub[p] == 0) {
                    //end of word, before end of pattern
                    //this is OK
                    break;
                }

                if(pwork[p] != psub[p]) {
                    if(pwork[p]=='?') {
                        pwork[p] = psub[p]; // the ? has a new value
                    } else if(psub[p] != '?') {
                        found = false;
                        break;
                    }
                }
            }

            if(!found) {
                // stop checking this pattern size.
                break;
            }

            psub += pattern;
        }

        if(found) {
            // we have found the smallest pattern, stop checking
            // printf("%s   --   %d\n", pstart, pattern);
            free(pwork);
            return pattern;
        }

        pattern++;
    }

    // Should never come here because the problem always have solutions
    free(pwork);
    return 1000000;
}

int main(int /*argc*/, char** /*argv*/) {
    u64 start = pchronoGetMicroSeconds();

    // PFile* pfile = pfileReadAll("data/day04_test01.txt");
    // PFile* pfile = pfileReadAll("data/day04_test02.txt");
    PFile* pfile = pfileReadAll("data/day04.txt");

    char* singleline = malloc(pfile->size);
    u32 singlelineCount = 0;

    if (pfile) {
        u64 res1 = 0;
        u64 res2 = 0;

        u32 len = 0;
        char* pstart = pfile->data;

        for (u32 i = 0; i < pfile->size; i++) {
            const char c = pfile->data[i];

            if (c == '\n' || i == pfile->size - 1) {
                // work here
                if(c == '\n') {
                    // replace the \n with 0 to enable easy
                    // strcpy in the next function.
                    pfile->data[i] = 0;                    
                }

                res1 += findMinPatternOfCode(pstart, len);

                pstart = pstart + len + 1; 
                len = 0;
            } else {
                singleline[singlelineCount++] = c;
                len++;
            }
        }

        singleline[singlelineCount] = 0;
        res2 = findMinPatternOfCode(singleline, singlelineCount);

        pchronoPrint(pchronoGetMicroSeconds() - start, "Total");
        printf("problem 1 : %lld\n", res1);
        printf("problem 2 : %lld\n", res2);

        free(singleline);
        pfileFree(pfile);
    }

    return 0;
}
