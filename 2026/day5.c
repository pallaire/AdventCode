#include "plib.h"
#include <string.h>

static inline u64 oct(u64 val) {
    u64 octal = 0;
    u64 digit = 1;
    while(val > 0) {
        octal += (val % 8) * digit;
        digit *= 10;
        val /= 8;
    }
    return octal; 
}

static inline u64 replaceInt(u64 val, u64 search, u64 replace) {
    u64 dest = 0;
    u64 digit = 1;

    // do/while instead of a while
    // because we need to handle 0->7 
    // if val is 0
    do {
        u64 last = val % 10;
        val /= 10;
        if(last == search) {
            dest += replace*digit;
        } else {
            dest += last*digit;
        }
        digit *= 10;
    } while(val > 0);
    return dest;
}

char operators[16];
u32 firstnums[16] = {0};
u32 secondnums[16] = {0};
u32 buttonsCount = 0;
u8 set[10000] = {0};
u64 setCount = 0;


static inline void computeCommands(u64 val, u32 depth, u32 maxdepth) {
    u64 stage[16] = {0};
    u64 res = 0;
    u64 newInSet = 0;

    for(u32 b = 0; b < buttonsCount; b++) {
        switch(operators[b]) {
            case '*':   res = val * firstnums[b]; break;
            case '/':   res = val / firstnums[b]; break;
            case 'a':   res = (val == 0) ? firstnums[b] : (val * 10) + firstnums[b]; break;
            case 'b':   res = val / 10; break;
            case 'o':   res = oct(val); break;
            case 'r':   res = replaceInt(val, firstnums[b], secondnums[b]); break;
        }

        if(res >= 10000) {
            res = 0;
        }

        if(set[res] == 0) {
            setCount++;
            set[res] = 1;
            newInSet++;
        }
        stage[b] = res;
    }

    // Go the the next level only if we added something here
    if(newInSet > 0) {
        if(depth != maxdepth) {
            for(u32 b = 0; b < buttonsCount; b++) {
                computeCommands(stage[b], depth+1, maxdepth);
            }
        }
    }
}

int main(int /*argc*/, char** /*argv*/) {
    u64 start = pchronoGetMicroSeconds();

    // PFile* pfile = pfileReadAll("data/day05_test01.txt");
    PFile* pfile = pfileReadAll("data/day05.txt");

    if (pfile) {
        u64 res1 = 0;
        u64 res2 = 0;
        u64 pos = 0;

        char* data = pfile->data; // for cleaner code


        // create an array of all the commands
        while(pos < pfile->size) {
            const char c = data[pos];

            if(c == '[' || c == ' ') {
                pos++;
                continue;
            } else if(c == '*' || c == '/') {
                operators[buttonsCount] = c;
                firstnums[buttonsCount] = data[pos+1] - '0';
                buttonsCount++;
                pos += 4;
            } else if(c == 'o') {
                operators[buttonsCount++] = c;
                pos += 5;
            } else if(c == 'b') {
                operators[buttonsCount++] = c;
                pos += 6;
            } else {
                // we have a number
                firstnums[buttonsCount] = data[pos] - '0';
                if(data[pos+1] == '-') {
                    operators[buttonsCount] = 'r';
                    secondnums[buttonsCount] = data[pos+3] - '0';
                    pos += 6;
                } else {
                    operators[buttonsCount] = 'a';
                    pos += 3;
                }
                buttonsCount++;
            }
        }

        computeCommands(0, 1, 3);
        for(u32 s = 0; s < 10000; s++) {
            if(set[s] == 1) {
                res1 += s;
            }
        }

        // Reset the set.
        memset(set, 0, sizeof(set));
        setCount = 0;

        computeCommands(0, 1, 1000000);
        for(u32 s = 0; s < 10000; s++) {
            if(set[s] == 1) {
                res2 += s;
            }
        }

        pchronoPrint(pchronoGetMicroSeconds() - start, "Total");
        printf("problem 1 : %lld\n", res1);
        printf("problem 2 : %lld\n", res2);

        pfileFree(pfile);
    }

    return 0;
}
