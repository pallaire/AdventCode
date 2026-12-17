#include "plib.h"
#include <string.h>

int main(int /*argc*/, char** /*argv*/) {
  u64 start = pchronoGetMicroSeconds();

//   PFile* pfile = pfileReadAll("data/day08_test01.txt");
  PFile* pfile = pfileReadAll("data/day08.txt");


  if(pfile) {
    // u64 res1 = 0;
    u64 res2 = 0;

    pfileFixLinesAtChar(pfile, '\n');

    // Parsing
    char word[2048];
    int wordlen = 0;
    int seedlen = 0;
    int pwstart = 0;
    int pwlen = 0;

    char* found = strchr(pfile->lines[0], ' ');
    while(true) {
        found++;
        const char c = *found;
        if(c==0) {
            break;
        }

        word[seedlen] = c;
        seedlen++;
        wordlen++;
    }

    found = strchr(pfile->lines[1], ':');
    pwstart = atoi(found+2);

    found = strchr(pfile->lines[2], ':');
    pwlen = atoi(found+2);


    // Creating and finding PW
    int step = 1;
    while(wordlen < (pwstart+pwlen)) {
        char* dest = word+wordlen+step-1;
        char* source = word+step-1;

        for(int i = 0; i < step; i++) {
            *dest = *source;
            dest--;
            source++;
        }
        wordlen += step;
        word[wordlen] = 0;
        step++;
    }

    char pw[32];
    strncpy(pw, word+pwstart-1,pwlen);
    pw[pwlen] = 0;


    pchronoPrint(pchronoGetMicroSeconds()-start, "Total");
    printf("problem 1 : %s\n", pw);
    printf("problem 2 : %lld\n", res2);

    pfileFree(pfile);
  }

  return 0;
}

