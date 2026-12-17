#define  _POSIX_C_SOURCE 199309L // to enable clock_gettime from time.h
#include <stdio.h>
#include <time.h>
#include "plib.h"

u64 pchronoGetMicroSeconds() {
  struct timespec ts;
  clock_gettime(CLOCK_REALTIME, &ts);
  return (u64) ((ts.tv_sec * 1000000) + (ts.tv_nsec / 1000));
}

void pchronoPrint(u64 ts, const char* label) {
	printf("Chrono : %s : Total runtime : %0.6fs      ( %0.3fms )      ( %lldμs )\n", label, ts/1000000.0f, ts/1000.0f, ts);
}
