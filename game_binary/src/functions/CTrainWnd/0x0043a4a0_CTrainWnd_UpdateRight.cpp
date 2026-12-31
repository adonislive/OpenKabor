#include "CTrainWnd.h"
// 0x0043a4a0 CTrainWnd_UpdateRight
// __thiscall, this=ESI, /Os, SEH (local CXStr dtor via __EH_prolog)
// Model: CGaugeWnd::SpecialToolTip 0x005c2d80 (inline CXStr copy ctor + INTERLOCKED_INCREMENT)
//        + CPetitionQWnd_FillFields (SetWindowText(CXStr) vtable[0xec], "%d" fmt)

#include "Interlocked.h"

#include "SkillManager.h"

#include "CXStr.h"
#include "CListWnd.h"
#include "EQ_PC.h"








void CTrainWnd::UpdateRight()   // 0x0043a4a0
{
    CXStr str;

    if (!g_pCharInfo) {
        return;
    }
    {
        if (PracticeCount) {
            ((CXStr*)(&str))->PrintString("%d", g_pCharInfo->PracticePoints); // 0x00578110; 0x005fb348
            PracticeCount->SetWindowTextA(str);
        }
        if (TrainButton) {
            TrainButton->IsEnabled = 0;
        }
        CListWnd* lw = SkillList;
        if (lw) {
            int curSel = lw->GetCurSel();
            if (curSel != -1 && g_pCharInfo->PracticePoints > 0) {
                EQ_PC* ci = g_pCharInfo;
                int total = ((ci->Platinum * 10 + ci->Gold) * 10 + ci->Silver) * 10 + ci->Copper;
                if (total >= Skills[curSel].Cost) {
                    int reqLevel = 1;
                    int lvl = Skills[curSel].SkillId;
                    if (lvl < 100) {
                        reqLevel = SkillDict[lvl]->MinLevel[ci->Class];
                    }
                    if (ci->Level >= reqLevel && TrainButton) {
                        TrainButton->IsEnabled = 1;
                    }
                }
            }
        }
        if (CoinCount[3]) {
            ((CXStr*)(&str))->PrintString("%d", g_pCharInfo->Copper); // 0x00578110; 0x005fb348
            CoinCount[3]->SetWindowTextA(str);
        }
        if (CoinCount[2]) {
            ((CXStr*)(&str))->PrintString("%d", g_pCharInfo->Silver); // 0x00578110; 0x005fb348
            CoinCount[2]->SetWindowTextA(str);
        }
        if (CoinCount[1]) {
            ((CXStr*)(&str))->PrintString("%d", g_pCharInfo->Gold); // 0x00578110; 0x005fb348
            CoinCount[1]->SetWindowTextA(str);
        }
        if (CoinCount[0]) {
            ((CXStr*)(&str))->PrintString("%d", g_pCharInfo->Platinum); // 0x00578110; 0x005fb348
            CoinCount[0]->SetWindowTextA(str);
        }
    }
}
