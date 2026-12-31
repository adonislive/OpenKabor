#include "EQ_PC.h"
#include <string.h>  // strcpy (the real C runtime header)



#include "EQ_Columns.h"
// 0x004ccd3c EQ_Columns_CheckForNewHighScore
// PPC names it (CheckForNewHighScore__10EQ_ColumnsFv); Mac has none; CGemsGameWnd::CheckForNewHighScore 0x0041de37 is its twin.
// Ours was UpdateHighScoreTable. It finds the score's place in the ten high scores, shifts the lower ones down, stores it and
// writes the file (WriteHighScores 0x004cccf8). Caller: SpawnNewBlock 0x004cc9db.
void EQ_Columns::CheckForNewHighScore()   // 0x004ccd3c
{
    unsigned int score = Current.Score;
    HS* src = &Current;
    int pos = 0;
    HS* p1 = HighScores;
    int j;
    while (pos < 10) {
        if (score >= (unsigned int)p1->Score) {
            j = 9;
            if (pos != 9 && pos < 9) {
                HS* p3 = &HighScores[9];
                do {
                    if (j - 1 >= 0) {
                        p3->Score = p3[-1].Score;
                        p3->Level = p3[-1].Level;
                        strcpy(p3[-1].Name, p3->Name);  // 0x005c63c0
                    }
                    j = j - 1;
                    p3--;
                } while (pos < j);
            }
            if (g_pCharInfo) {
                strcpy(Current.Name, g_pCharInfo->Name);  // 0x005c63c0
            }
            HighScores[pos] = *src;
            NewHighScoreIndex = pos;
            WriteHighScores(); // 0x004cccf8
            return;
        }
        pos++;
        p1++;
    }
    return;
}
