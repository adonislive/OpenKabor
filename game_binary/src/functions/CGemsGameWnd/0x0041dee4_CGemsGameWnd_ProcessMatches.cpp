#include "CGemsGameWnd.h"
#include "EQPlayer.h"
// 0x0041dee4 CGemsGameWnd_ProcessMatches
// Mac (__ZN12CGemsGameWnd14ProcessMatchesEi), PPC (ProcessMatches__12CGemsGameWndFi) and MMOBUGS's list (EQClasses.h:1999);
// ours: ProcessMatchedGems. For three or more matched gems it plays a sound, starts the gem's special mode when the match is
// long enough (ActivateSpecialMode 0x0041da1c), and for each matched cell marks the blocks above it falling
// (MarkHigherBlocksFalling 0x0041dd38) and scores (DoMatchScore 0x0041d432). Caller: CheckForMatches 0x0041df66 (four calls).
#include "EQ_Columns.h"
void CGemsGameWnd::ProcessMatches(int matchCount)   // 0x0041dee4
{
    if (matchCount > 2) {
        int gemType = Matches[0].cell->BlockType;
        g_pSelf->PlaySoundA(0x89); // 0x0050c23e
        if ((BadSpecial(gemType) ? matchCount - 2 : matchCount - 3) > 0) // 0x0041d9f2
            ActivateSpecialMode(gemType); // 0x0041da1c
        int i = 0;
        if (matchCount > 0) {
            do {
                MarkHigherBlocksFalling(Matches[i].col, Matches[i].row); // 0x0041dd38
                DoMatchScore(i); // 0x0041d432
                if (i > 0)
                    ((EQ_Columns*)this)->ResetColumnCell((EQ_Cell*)Matches[i].cell);   // 0x004ccf2d: the original calls EQ_Columns' body here
                i++;
            } while (i < matchCount);
        }
    }
}
