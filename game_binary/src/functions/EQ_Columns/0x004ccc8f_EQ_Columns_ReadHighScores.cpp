#include "EQ_Columns.h"
#include <stdio.h>  // fopen, fread, fclose (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
extern "C" char string_Solo[];   // 0x00607480
extern "C" char string_ChsDat[];   // 0x005fd160
// 0x004ccc8f EQ_Columns_ReadHighScores
// Mac names it (__ZN10EQ_Columns14ReadHighScoresEv): it reads the high-score file, the pair of WriteHighScores 0x004cccf8.
void EQ_Columns::ReadHighScores()   // 0x004ccc8f
{
    void* f = fopen(string_ChsDat, "rb");  // 0x005c7486; 0x005fd160; 0x005fd168
    if(!f) { InitializeHighScores(); return; } // 0x004ccc75
    int i = 0;
    do {
        fread(&HighScores[i], 0x28, 1, (FILE*)f);  // 0x005c733e
        if((unsigned int)HighScores[i].Score > 0 && !HighScores[i].Name[0]) {
            strcpy(HighScores[i].Name, string_Solo);  // 0x005c63c0; 0x00607480
        }
        i++;
    } while(i < 10);
    fclose((FILE*)f);  // 0x005c72c1
}
