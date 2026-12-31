
// 0x004cccf8 EQ_Columns_WriteHighScores
// Mac names it (__ZN10EQ_Columns15WriteHighScoresEv); PPC has none. Ours was SaveHighScoresToFile. It writes the ten high scores
// to the file, the pair of ReadHighScores 0x004ccc8f. Caller: CheckForNewHighScore 0x004ccd3c.
#include <stdio.h>  // fclose (the real C runtime header)
typedef int (__cdecl *FcloseFn)(void*);
#include "EQ_Columns.h"
extern "C" char string_ChsDat[];   // 0x005fd160
void EQ_Columns::WriteHighScores()   // 0x004cccf8
{
    void* f = fopen(string_ChsDat, "wb");  // 0x005c7486; 0x005fd160; 0x005fd16c
    if(f) {
        int i = 0;
        do {
            fwrite(&HighScores[i], 0x28, 1, (FILE*)f);  // 0x005c7499
            i++;
        } while(i < 10);
        ((FcloseFn)fclose)(f);  // 0x005c72c1; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    }
}
