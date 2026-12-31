#include "EQPlayer.h"
// Verify: python tools/verify.py <addr> <obj> <func_name>

#include "EQMisc.h"

// 0x0041d432 CGemsGameWnd_DoMatchScore
// MMOBUGS's list's name only (EQClasses.h:1993, void DoMatchScore(int)); Mac and PPC have no such name. Ours: UpdateScore.
// It adds (n x n + 1) x 225 to the score, negated under special 0x99 and doubled under 0x96. Callers: AdvanceToNextWave
// 0x0041d37f, ProcessMatches 0x0041dee4.
#include "CGemsGameWnd.h"
void CGemsGameWnd::DoMatchScore(int matchSize)   // 0x0041d432
{
    int sq = matchSize * matchSize;
    int pts = sq * 0xe1 + 0xe1;
    if (ActiveSpecial == 0x99) {
        pts = -pts;
    } else if (ActiveSpecial == 0x96) {
        pts = pts + pts;
    }
    Current.Score += pts;
}
