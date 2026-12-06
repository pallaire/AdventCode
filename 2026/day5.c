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

static inline u64 computeCommand(u64 val, char operator, u32 num1, u32 num2) {
    switch(operator) {
        case '*':   return val * num1;
        case '/':   return val / num1;
        case 'a':   return (val == 0) ? num1 : (val * 10) + num1;
        case 'b':   return val / 10;
        case 'o':   return oct(val);
        case 'r':   return replaceInt(val, num1, num2);
        default:
            printf("ERROR computeCommand invalid %c\n", operator);
            return 0;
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

        char operators[16];
        u32 firstnums[16] = {0};
        u32 secondnums[16] = {0};
        u32 count = 0;

        // create an array of all the commands
        while(pos < pfile->size) {
            const char c = data[pos];

            if(c == '[' || c == ' ') {
                pos++;
                continue;
            } else if(c == '*' || c == '/') {
                operators[count] = c;
                firstnums[count] = data[pos+1] - '0';
                count++;
                pos += 4;
            } else if(c == 'o') {
                operators[count++] = c;
                pos += 5;
            } else if(c == 'b') {
                operators[count++] = c;
                pos += 6;
            } else {
                // we have a number
                firstnums[count] = data[pos] - '0';
                if(data[pos+1] == '-') {
                    operators[count] = 'r';
                    secondnums[count] = data[pos+3] - '0';
                    pos += 6;
                } else {
                    operators[count] = 'a';
                    pos += 3;
                }
                count++;
            }
        }

        u64 resx, resy, resz; 
        u64 setsize = 10000;
        u8 set[10000] = {0};

        for(u32 x = 0; x < count; x++) {
            resx = computeCommand(0, operators[x], firstnums[x], secondnums[x]);  
            if(resx == 0) {
                continue;
            }
            set[resx] = 1;  

            for(u32 y = 0; y < count; y++) {
                resy = computeCommand(resx, operators[y], firstnums[y], secondnums[y]);    
                if(resy == 0) {
                    continue;
                }
                set[resy] = 1;  

                for(u32 z = 0; z < count; z++) {
                    resz = computeCommand(resy, operators[z], firstnums[z], secondnums[z]);    
                    set[resz] = 1;  
                }
            }
        }

        for(u32 s = 0; s < setsize; s++) {
            if(set[s] == 1) {
                res1 += s;
            }
        }

        pchronoPrint(pchronoGetMicroSeconds() - start, "Total");
        printf("problem 1 : %ld\n", res1);
        printf("problem 2 : %ld\n", res2);

        pfileFree(pfile);
    }

    return 0;
}
