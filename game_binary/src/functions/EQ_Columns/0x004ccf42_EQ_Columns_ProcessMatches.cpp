#include "EQPlayer.h"

// 0x004ccf42 EQ_Columns_ProcessMatches
// Mac (__ZN10EQ_Columns14ProcessMatchesEi) and PPC name it, the same signature; ours was ProcessMatchedColumns. For three or
// more matched gems it plays a sound, may start a special's mode (ActivateSpecialMode 0x004cce44), scores each match and clears
// the cells. Caller: CheckForMatches 0x004ccfc4.
#include "EQ_Columns.h"
void EQ_Columns::ProcessMatches(int matchCount)   // 0x004ccf42
{
    if(matchCount > 2) {
        int keyCode = *(int*)Matches[0].Cell;
        g_pSelf->PlaySoundA(0x89);  // 0x0050c23e (0x007f94cc)
        if(IsSpecialKeyCode(keyCode)) { // 0x004cce18
            if(matchCount - 2 > 0) ActivateSpecialMode(keyCode); // 0x004cce44
        } else {
            if(matchCount - 3 > 0) ActivateSpecialMode(keyCode); // 0x004cce44
        }
        int i = 0;
        if(matchCount > 0) {
            do {
                MarkColumnCellsAsActive(Matches[i].Col, Matches[i].Row); // 0x004cceef
                UpdateScoreBasedOnLevel(i); // 0x004ccde1
                if(i > 0) ResetColumnCell(Matches[i].Cell);
                i++;
            } while(i < matchCount);
        }
    }
}
