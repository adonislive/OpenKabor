#include "EQMisc.h"

// 0x004ccc75 EQ_Columns_InitializeHighScores
#include "EQ_Columns.h"
void EQ_Columns::InitializeHighScores()   // 0x004ccc75
{
    int i;
    for (i = 0; i < 10; i++) {
        HighScores[i].Score = 0;
        HighScores[i].Level = 0;
        HighScores[i].Name[0] = 0;
    }
}
