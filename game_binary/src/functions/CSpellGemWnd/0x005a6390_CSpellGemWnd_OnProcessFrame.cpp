#include "CSpellGemWnd.h"
// 0x005a6390 CSpellGemWnd::OnProcessFrame (Mac, MMOBUGS; our earlier name: ProcessFrameAnimation)


#pragma optimize("t", on)
int CSpellGemWnd::OnProcessFrame()   // 0x005a6390
{
    int result = -1;
    if (CXWnd::OnProcessFrame() >= 0) {   // 0x00573490 (was the stand-in ((stub_5a6390_v*)this)->g_0x00573490())
        if (spellstate != 0) {
            if (spellstate == 1) {
                if (gemTintStage < 10)
                    gemTintStage++;
            } else if (gemTintStage < 1) {
                spellstate = 0;
            } else {
                gemTintStage--;
            }
        }
        result = 0;
    }
    return result;
}
