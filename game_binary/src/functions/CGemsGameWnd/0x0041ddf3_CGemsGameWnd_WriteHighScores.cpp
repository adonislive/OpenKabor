
// 0x0041ddf3 CGemsGameWnd_WriteHighScores
// MMOBUGS's list's name only (EQClasses.h:2008, void WriteHighScores(void)); Mac and PPC have no such name. Ours:
// SaveHighScores. It writes the ten entries to the high-score file. Caller: CheckForNewHighScore 0x0041de37.
// (EQ_Columns::WriteHighScores 0x004cccf8, Mac's name, is the older overlay's own.)
#include <stdio.h>  // fopen, fwrite, fclose (the real C runtime header)
#include "CGemsGameWnd.h"
extern "C" char string_ChsDat[];   // 0x005fd160
void CGemsGameWnd::WriteHighScores()   // 0x0041ddf3
{
    void* f = fopen(string_ChsDat, "wb");  // 0x005c7486; 0x005fd160; 0x005fd16c
    if (f) {
        int k = 0;
        int i = 10;
        do { fwrite(&HighScoreEntries[k], 0x48, 1, (FILE*)f); k++; i--; } while (i != 0);  // 0x005c7499
        fclose((FILE*)f);  // 0x005c72c1
    }
}
