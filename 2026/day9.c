#include "plib.h"

// #define FOURCC(s) \
//     (((uint32_t)(s)[0] << 24) | \
//      ((uint32_t)(s)[1] << 16) | \
//      ((uint32_t)(s)[2] <<  8) | \
//      ((uint32_t)(s)[3]))


#define EMPTY 0
#define BLOCK 1
#define VERTICAL 2
#define HORIZONTAL 3

int main(int /*argc*/, char** /*argv*/) {
  u64 start = pchronoGetMicroSeconds();

  // PFile* pfile = pfileReadAll("data/day09_test01.txt");
  PFile* pfile = pfileReadAll("data/day09.txt");


  if(pfile) {
    u64 res1 = 0;
    u64 res2 = 0;

    P2D* p2d = p2dAlloc(pfile->data, pfile->size, '#');
    i64 w = p2d->w;
    i64 h = p2d->h;
    u64 count = 1;
    char** map = p2d->map;

    // p2dPrint(p2d);


    // fix the 4 corners
    map[1][1]     = 'F';
    map[1][w-2]   = '7';
    map[h-2][1]   = 'L';
    map[h-2][w-2] = 'J';

    char p, t, b, l, r;
    char ts, bs, ls, rs;

    // ASCII
    // 7 = 55
    // F = 70
    // L = 76
    // J = 74
    // | = 124
    // - = 45
    // # = 35





    while(count > 0) {
        count = 0;

        for(i64 y = 1; y < h-1; y++) {
            for(i64 x = 1; x < w-1; x++) {
              p = map[y][x];
              if(p != '.') {
                continue;
              }

              t = map[y-1][x];
              b = map[y+1][x];
              l = map[y][x-1];
              r = map[y][x+1];
              
              if(t=='.') {
                ts = EMPTY;
              } else if(t=='7' || t=='F' || t=='|') {
                ts = VERTICAL;
              } else {
                ts = BLOCK;
              }
            
              if(b=='.') {
                bs = EMPTY;
              } else if(b=='J' || b=='L' || b=='|') {
                bs = VERTICAL;
              } else {
                bs = BLOCK;
              }

              if(l=='.') {
                ls = EMPTY;
              } else if(l=='L' || l=='F' || l=='-') {
                ls = HORIZONTAL;
              } else {
                ls = BLOCK;
              }

              if(r=='.') {
                rs = EMPTY;
              } else if(r=='7' || r=='J' || r=='-') {
                rs = HORIZONTAL;
              } else {
                rs = BLOCK;
              }


              if(ts==VERTICAL && bs==VERTICAL) {
                map[y][x] = '|';
                count++;
              } 
              else if((ts==VERTICAL && ls==BLOCK && rs==BLOCK) || (bs==VERTICAL && ls==BLOCK && rs==BLOCK)) {
                map[y][x] = '|';
                count++;
              } 
              else if(ts==EMPTY && bs==EMPTY && ls==BLOCK && rs==BLOCK) {
                map[y][x] = '|';
                count++;
              } 

              else if(ls==HORIZONTAL && rs==HORIZONTAL) {
                map[y][x] = '-';
                count++;
              } 
              else if((ls==HORIZONTAL && ts==BLOCK && bs==BLOCK) || (rs==HORIZONTAL && ts==BLOCK && bs==BLOCK)) {
                map[y][x] = '-';
                count++;
              }
              else if(ts==BLOCK && bs==BLOCK && ls==EMPTY && rs==EMPTY) {
                map[y][x] = '-';
                count++;
              } 

              else if((ls==HORIZONTAL && bs==VERTICAL) || (ts==BLOCK && bs==VERTICAL && rs==BLOCK) || (ls==HORIZONTAL && ts==BLOCK && rs==BLOCK)) {
                map[y][x] = '7';
                count++;
              } 
              else if(ts==BLOCK && bs==EMPTY && ls==EMPTY && rs==BLOCK) {
                map[y][x] = '7';
                count++;
              } 

              else if((rs==HORIZONTAL && bs==VERTICAL) || (ts==BLOCK && bs==VERTICAL && ls==BLOCK) || (rs==HORIZONTAL && ts==BLOCK && ls==BLOCK)) {
                map[y][x] = 'F';
                count++;
              } 
              else if(ts==BLOCK && bs==EMPTY && ls==BLOCK && rs==EMPTY) {
                map[y][x] = 'F';
                count++;
              } 

              else if((ls==HORIZONTAL && ts==VERTICAL) || (ts==VERTICAL && bs==BLOCK && rs==BLOCK) || (ls==HORIZONTAL && bs==BLOCK && rs==BLOCK))
              {
                map[y][x] = 'J';
                count++;
              } 
              else if(ts==EMPTY && bs==BLOCK && ls==EMPTY && rs==BLOCK) {
                map[y][x] = 'J';
                count++;
              } 

              else if((rs==HORIZONTAL && ts==VERTICAL) || (ts==VERTICAL && bs==BLOCK && ls==BLOCK) || (rs==HORIZONTAL && bs==BLOCK && ls==BLOCK)) {
                map[y][x] = 'L';
                count++;
              } 
              else if(ts==EMPTY && bs==BLOCK && ls==BLOCK && rs==EMPTY) {
                map[y][x] = 'L';
                count++;
              } 
            }
        }
    }

    // p2dPrint(p2d);


    char printtime[128] = {0};
    printtime['|'] = 2;
    printtime['-'] = 3;
    printtime['F'] = 5;
    printtime['7'] = 7;
    printtime['L'] = 11;
    printtime['J'] = 13;
    for(i64 y = 1; y < h-1; y++) {
        for(i64 x = 1; x < w-1; x++) {
          res1 += printtime[(int)map[y][x]] * (y + ((x-1) * 1000));
        }
    }

    pchronoPrint(pchronoGetMicroSeconds()-start, "Total");
    printf("problem 1 : %lld\n", res1);
    printf("problem 2 : %lld\n", res2);

    pfileFree(pfile);
  }

  return 0;
}

