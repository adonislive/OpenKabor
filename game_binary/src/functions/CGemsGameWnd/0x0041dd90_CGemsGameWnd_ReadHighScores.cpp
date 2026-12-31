
// 0x0041dd90 CGemsGameWnd_ReadHighScores
// MMOBUGS's list's name only (EQClasses.h:2001, void ReadHighScores(void)); Mac and PPC have no such name. Ours:
// LoadGemsGameHighScores. It reads the ten entries from the high-score file, or clears them when there is no file
// (ClearHighScores 0x0041dd76). Caller: Init 0x0041d1bf.
#include <stdio.h>  // fopen, fread, fclose (the real C runtime header)
#include "CGemsGameWnd.h"
extern "C" char string_ChsDat[];   // 0x005fd160
void CGemsGameWnd::ReadHighScores()   // 0x0041dd90
{
    void* f = fopen(string_ChsDat, "rb");  // 0x005c7486; 0x005fd160; 0x005fd168
    if (!f) { ClearHighScores(); return; } // 0x0041dd76
    int k = 0;
    int i = 10;
    do {
        unsigned int nr = fread(&HighScoreEntries[k], 0x48, 1, (FILE*)f);  // 0x005c733e
        if (nr < 1 || HighScoreEntries[k].Level < 0) { HighScoreEntries[k].Name[0] &= 0; HighScoreEntries[k].Score = 0; HighScoreEntries[k].Level = 0; }
        k++; i--;
    } while (i != 0);
    fclose((FILE*)f);  // 0x005c72c1
}
