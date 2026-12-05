#ifndef __PUTILS__
#define __PUTILS__


u32 howManyDigits(u64 number);
u64 hash64(const void* data, u64 len);

static inline int min(int a, int b) {
    return (a < b) ? a : b;
}

static inline int max(int a, int b) {
    return (a > b) ? a : b;
}
#endif
