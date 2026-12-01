#include "plib.h"

// Get how many digits there are in a number
// This can be done with math, but it is slower
// floor( log10(number) ) + 1 
u32 howManyDigits(u64 number) {
    if (number >= 1000000000ULL) return 10;
    if (number >= 100000000ULL)  return 9;
    if (number >= 10000000ULL)   return 8;
    if (number >= 1000000ULL)    return 7;
    if (number >= 100000ULL)     return 6;
    if (number >= 10000ULL)      return 5;
    if (number >= 1000ULL)       return 4;
    if (number >= 100ULL)        return 3;
    if (number >= 10ULL)         return 2;
    return 1;
}

