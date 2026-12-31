#include "CGemsGameWnd.h"
#include "EQ_PC.h"
// 0x0041de37 CGemsGameWnd_CheckForNewHighScore - EXP: force j reload via saved temp
#include <string.h>  // strcpy (the real C runtime header)

#pragma optimize("y", off)

void CGemsGameWnd::CheckForNewHighScore()   // 0x0041de37
{
    int pos = 0;
    int j;
    while (pos < 10) {
        if ((unsigned int)Current.Score > (unsigned int)HighScoreEntries[pos].Score) {
            j = 9;
            if (pos != 9 && pos < 9) {
                int k = 9;
                do {
                    j = j - 1;
                    int t = j;
                    if (t >= 0) {
                        HighScoreEntries[k].Score = HighScoreEntries[k - 1].Score;
                        HighScoreEntries[k].Level = HighScoreEntries[k - 1].Level;
                        strcpy(HighScoreEntries[k].Name, HighScoreEntries[k - 1].Name);  // 0x005c63c0
                    }
                    k--;
                    j = t;
                } while (j > pos);
            }
            if (g_pCharInfo) {
                strcpy(Current.Name, g_pCharInfo->Name);  // 0x005c63c0
            }
            HighScoreEntries[pos] = Current;
            NewHighScoreIndex = pos;
            WriteHighScores(); // 0x0041ddf3
            return;
        }
        pos++;
    }
    return;
}
#pragma optimize("", on)
