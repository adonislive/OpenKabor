#include "CGemsGameWnd.h"
#include "EQPlayer.h"
// Verify: python tools/verify.py <addr> <obj> <func_name>

#include "EQMisc.h"

// 0x0041dd76 CGemsGameWnd_ClearHighScores
// MMOBUGS's list's name only (EQClasses.h:1992, void ClearHighScores(void)); Mac and PPC have no such name. Ours:
// InitializeGemsGameScores. It empties the ten high-score entries. Caller: ReadHighScores 0x0041dd90.
void CGemsGameWnd::ClearHighScores()   // 0x0041dd76
{
    for (int i = 0; i < 10; i++) {
        HighScoreEntries[i].Score = 0;
        HighScoreEntries[i].Level = 0;
        HighScoreEntries[i].Name[0] = 0;
    }
}
